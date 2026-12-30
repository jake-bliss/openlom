#include <execinfo.h>
#include <dlfcn.h>
#include <pthread.h>
#include <signal.h>
#include <time.h>
#include <unistd.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include "lom_platform.h"
#include "lom_headless.h"
#include "lom_native.h"
#include "com_internal.h"

#define DDSD_V1 0x6c
#define DD_LPSURFACE64 0x28
#define CAPS_PRIMARY 0x8a00u
#define CAPS_OFFSCREEN 0x840u

enum {
    DDSD_CAPS = 0x1, DDSD_HEIGHT = 0x2, DDSD_WIDTH = 0x4, DDSD_PITCH = 0x8, DDSD_LPSURFACE = 0x800, DDSD_PIXELFORMAT = 0x1000, DDSD_CKSRCBLT = 0x10000,
    DDSCAPS_OFFSCREENPLAIN = 0x40, DDSCAPS_PRIMARYSURFACE = 0x200, DDSCAPS_SYSTEMMEMORY = 0x800,
    DDPF_PALETTEINDEXED8 = 0x20, DDPF_RGB = 0x40,
    DDBLT_ASYNC = 0x200, DDBLT_COLORFILL = 0x400, DDBLT_DDFX = 0x800, DDBLT_KEYSRC = 0x8000, DDBLT_KEYSRCOVERRIDE = 0x10000, DDBLT_WAIT = 0x1000000,
    DDBLTFX_MIRRORLEFTRIGHT = 2, DDBLTFX_MIRRORUPDOWN = 4,
    DDBLTFAST_SRCCOLORKEY = 1, DDBLTFAST_WAIT = 0x10, DDBLTFAST_DONOTWAIT = 0x20,
    DDLOCK_WAIT = 1, DDLOCK_EVENT = 2, DDLOCK_READONLY = 0x10, DDLOCK_WRITEONLY = 0x20,
    DDCKEY_SRCBLT = 8, DDPCAPS_8BIT = 4, DDPCAPS_INITIALIZE = 8, DDPCAPS_ALLOW256 = 0x40, DDFLIP_WAIT = 1,
    BLT_KNOWN = DDBLT_WAIT | DDBLT_KEYSRC | DDBLT_DDFX | DDBLT_KEYSRCOVERRIDE | DDBLT_COLORFILL | DDBLT_ASYNC,
    FX_KNOWN = DDBLTFX_MIRRORLEFTRIGHT | DDBLTFX_MIRRORUPDOWN,
    BF_KNOWN = DDBLTFAST_SRCCOLORKEY | DDBLTFAST_WAIT | DDBLTFAST_DONOTWAIT,
    SURFACE_KNOWN_CAPS = DDSCAPS_OFFSCREENPLAIN | DDSCAPS_SYSTEMMEMORY
};

typedef struct { uint32_t lo, hi; } dd_ckey;
typedef struct {
    uint32_t dwSize, dwFlags, dwHeight, dwWidth, lPitch, dwBackBufferCount, dwMipMapCount, dwAlphaBitDepth, dwReserved, lpSurface32;
    dd_ckey ckDestOverlay, ckDestBlt, ckSrcOverlay, ckSrcBlt;
    struct { uint32_t dwSize, dwFlags, dwFourCC, dwRGBBitCount, dwRBitMask, dwGBitMask, dwBBitMask, dwRGBAlphaBitMask; } pf;
    uint32_t caps;
} dd_desc;
typedef struct {
    uint32_t dwSize, dwDDFX, dwROP, dwDDROP, dwRotationAngle, dwZBufferOpCode, dwZBufferLow, dwZBufferHigh, dwZBufferBaseDest, dwZDestConstBitDepth, dwZDestConst,
        dwZSrcConstBitDepth, dwZSrcConst, dwAlphaEdgeBlendBitDepth, dwAlphaEdgeBlend, dwReserved, dwAlphaDestConstBitDepth, dwAlphaDestConst,
        dwAlphaSrcConstBitDepth, dwAlphaSrcConst, dwFillColor;
    dd_ckey ckDest, ckSrc;
} dd_bltfx;
typedef struct { int32_t left, top, right, bottom; } dd_rect;
typedef struct { uint8_t r, g, b, flags; } dd_pe;

_Static_assert(sizeof(dd_desc) == DDSD_V1 && offsetof(dd_desc, lpSurface32) == 0x24 && offsetof(dd_desc, ckSrcBlt) == 0x40 && offsetof(dd_desc, pf) == 0x48 && offsetof(dd_desc, caps) == 0x68, "dd_desc");
_Static_assert(sizeof(dd_bltfx) == 100 && offsetof(dd_bltfx, dwFillColor) == 0x50 && offsetof(dd_bltfx, ckSrc) == 0x5c, "dd_bltfx");
_Static_assert(sizeof(dd_rect) == 16 && sizeof(dd_pe) == 4, "small structs");
_Static_assert(DD_LPSURFACE64 >= offsetof(dd_desc, ckDestOverlay) && DD_LPSURFACE64 + 8 <= offsetof(dd_desc, ckSrcOverlay), "lpSurface64 slot");

typedef struct dds dds;
typedef struct ddp ddp;
typedef struct { const void *const *vt; int32_t ref; } ddo;
struct ddp {
    const void *const *vt;
    int32_t ref;
    dd_pe e[256];
    dds *attached;
};
struct dds {
    const void *const *vt;
    int32_t ref;
    lom_surface *s;
    int primary, w, h, locks, key_on;
    uint32_t key_lo, key_hi;
    ddp *pal;
    dds *pal_next;
};

lom_surface *lom_com_frame;
int32_t lom_com_dirty;
uint32_t lom_com_last_present;
static uintptr_t g_owner;
static int32_t g_prim_locks;
static uint32_t g_present_ms = 100;
static int g_nowin;

static int env_on(const char *n)
{
    const char *v = getenv(n);
    return v && v[0] && v[0] != '0';
}

static void unsup(const char *what, unsigned v) { lom_log(LOM_LOG_WARN, "com unsupported %s %08x", what, v); }

static uintptr_t self_id(void) { return (uintptr_t)pthread_self(); }

static int window_elapsed(void) { return (uint32_t)(lom_ticks_peek() - lom_com_last_present) >= g_present_ms; }

void lom_native_dd_pace(void)
{
    if ((uint32_t)(lom_ticks_peek() - lom_com_last_present) >= 16) lom_native_dd_tick();
}

#define LOM_SCROLL_STEP_MS 75

int lom_native_scroll_due(void)
{
    static uint32_t next;
    uint32_t now = (uint32_t)lom_ticks_peek();
    int32_t late = (int32_t)(now - next);
    if (late < 0 && late > -LOM_SCROLL_STEP_MS) return 0;
    next = (late >= 0 && late < LOM_SCROLL_STEP_MS ? next : now) + LOM_SCROLL_STEP_MS;
    if (getenv("LOM_SCROLL_TRACE")) fprintf(stderr, "scrollstep %u\n", (unsigned)now);
    return 1;
}

#ifdef _WIN32
void (*lom_frame_shown)(void);
#endif

static void show_frame(const void *from)
{
    if (getenv("LOM_PRESENT_TRACE")) {
        Dl_info di;
        lom_com_present_trace(dladdr(from, &di) && di.dli_sname ? di.dli_sname : "?");
    }
    if (lom_gfx_ensure(lom_headless() != 0, !env_on("LOM_T4_LINEAR")) == LOM_OK) lom_present(lom_com_frame);
    else if (!g_nowin) {
        g_nowin = 1;
        unsup("present-no-window", 0);
    }
#ifdef _WIN32
    if (lom_frame_shown) lom_frame_shown();
#endif
}

void lom_native_dd_tick(void)
{
    if (!lom_com_frame || !__atomic_exchange_n(&lom_com_dirty, 0, __ATOMIC_SEQ_CST)) return;
    lom_com_last_present = lom_ticks_peek();
    show_frame(__builtin_return_address(0));
}

static void flush_due(int force)
{
    if (!lom_com_frame || !lom_com_dirty || g_owner != self_id()) return;
    if (force && g_prim_locks > 0) return;
    if (!force && !window_elapsed()) return;
    lom_native_dd_tick();
}

void lom_native_dd_flush(int force) { flush_due(force); }

__attribute__((disable_tail_calls)) void lom_native_dd_closing(void)
{
    if (!lom_com_frame || !lom_com_dirty || g_owner != self_id() || g_prim_locks > 0) return;
    show_frame((const void *)lom_native_dd_closing);
}

static void dd_enter(void) { flush_due(0); }

static void primary_written(void)
{
    lom_com_dump_written();
    __atomic_store_n(&lom_com_dirty, 1, __ATOMIC_SEQ_CST);
    if (!g_owner) g_owner = self_id();
    if (window_elapsed()) lom_native_dd_tick();
}

void lom_native_dd_screen_fill(int left, int top, int right, int bottom, uint16_t rgb565)
{
    lom_rect r = {left, top, right - left, bottom - top};
    if (lom_com_frame && r.w > 0 && r.h > 0) lom_surface_fill(lom_com_frame, &r, rgb565);
}

void lom_native_dd_screen_written(void)
{
    if (lom_com_frame) primary_written();
}

static int32_t hr_of(int rc)
{
    if (rc == LOM_OK) return DD_OK;
    if (rc == LOM_E_RECT) return DDERR_INVALIDRECT;
    if (rc == LOM_E_UNSUPPORTED) return E_NOTIMPL_;
    if (rc == LOM_E_ARG) return E_INVALIDARG_;
    return E_FAIL_;
}

static int rect_ok(const dd_rect *r) { return r->right > r->left && r->bottom > r->top; }

static void to_lr(lom_rect *o, const dd_rect *r)
{
    o->x = r->left;
    o->y = r->top;
    o->w = r->right - r->left;
    o->h = r->bottom - r->top;
}

static lom_surface *sf(dds *d) { return d->primary ? lom_com_frame : d->s; }

static void fill_desc(dds *d, dd_desc *o)
{
    lom_surface *s = sf(d);
    int idx = lom_surface_format(s) == LOM_PIX_INDEXED8;
    memset(o, 0, sizeof *o);
    o->dwSize = DDSD_V1;
    o->dwFlags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH | DDSD_PITCH | DDSD_PIXELFORMAT;
    o->dwWidth = (uint32_t)d->w;
    o->dwHeight = (uint32_t)d->h;
    o->lPitch = (uint32_t)lom_surface_pitch(s);
    o->caps = d->primary ? CAPS_PRIMARY : CAPS_OFFSCREEN;
    o->pf.dwSize = sizeof o->pf;
    if (idx) {
        o->pf.dwFlags = DDPF_PALETTEINDEXED8 | DDPF_RGB;
        o->pf.dwRGBBitCount = 8;
    } else {
        o->pf.dwFlags = DDPF_RGB;
        o->pf.dwRGBBitCount = 16;
        o->pf.dwRBitMask = 0xf800;
        o->pf.dwGBitMask = 0x07e0;
        o->pf.dwBBitMask = 0x001f;
    }
    if (d->key_on) {
        o->dwFlags |= DDSD_CKSRCBLT;
        o->ckSrcBlt.lo = d->key_lo;
        o->ckSrcBlt.hi = d->key_hi;
    }
}

static void pal_grey(dds *d)
{
    uint8_t rgb[768];
    for (int i = 0; i < 256; i++) rgb[i * 3] = rgb[i * 3 + 1] = rgb[i * 3 + 2] = (uint8_t)i;
    lom_surface_set_palette(d->s, rgb);
}

static void pal_apply(ddp *p, dds *d)
{
    uint8_t rgb[768];
    for (int i = 0; i < 256; i++) {
        rgb[i * 3] = p->e[i].r;
        rgb[i * 3 + 1] = p->e[i].g;
        rgb[i * 3 + 2] = p->e[i].b;
    }
    lom_surface_set_palette(d->s, rgb);
}

static int32_t qi_none(void *t, const void *iid, void **pp)
{
    (void)t;
    (void)iid;
    unsup("QueryInterface", 0);
    if (pp) *pp = NULL;
    return E_NOINTERFACE_;
}

static uint32_t ref_add(ddo *t) { return (uint32_t)INC(&t->ref); }

static uint32_t ddo_release(ddo *t)
{
    int32_t r = DEC(&t->ref);
    if (r == 0) free(t);
    return (uint32_t)r;
}

static void pal_detach(dds *d)
{
    if (!d->pal) return;
    for (dds **at = &d->pal->attached; *at; at = &(*at)->pal_next)
        if (*at == d) {
            *at = d->pal_next;
            break;
        }
}

static uint32_t ddp_release(ddp *p)
{
    int32_t r = DEC(&p->ref);
    if (r == 0) {
        for (dds *d = p->attached; d; d = d->pal_next) d->pal = NULL;
        free(p);
    }
    return (uint32_t)r;
}

static uint32_t dds_release(dds *d)
{
    int32_t r = DEC(&d->ref);
    if (r == 0) {
        pal_detach(d);
        if (d->s) lom_surface_destroy(d->s);
        free(d);
    }
    return (uint32_t)r;
}

#define STUB(name, n, ...) _Pragma("GCC diagnostic push") _Pragma("GCC diagnostic ignored \"-Wunused-parameter\"") static int32_t name(__VA_ARGS__) { unsup(#name, n); return E_NOTIMPL_; } _Pragma("GCC diagnostic pop")
#define A1 void *a
#define A2 void *a, uint32_t b
#define A3 void *a, uint32_t b, uint32_t c
#define A4 void *a, uint32_t b, uint32_t c, uint32_t d
#define A5 void *a, uint32_t b, uint32_t c, uint32_t d, uint32_t e
#define A6 void *a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f

static int32_t ok1(void *a)
{
    (void)a;
    return DD_OK;
}

STUB(dd_CreateClipper, 4, A4)
STUB(dd_DuplicateSurface, 3, A3)
STUB(dd_EnumDisplayModes, 5, A5)
STUB(dd_EnumSurfaces, 5, A5)
STUB(dd_FlipToGDISurface, 1, A1)
STUB(dd_GetCaps, 3, A3)
STUB(dd_GetDisplayMode, 2, A2)
STUB(dd_GetFourCCCodes, 3, A3)
STUB(dd_GetGDISurface, 2, A2)
STUB(dd_GetMonitorFrequency, 2, A2)
STUB(dd_GetScanLine, 2, A2)
STUB(dd_GetVerticalBlankStatus, 2, A2)
STUB(dd_Initialize, 2, A2)

extern const void *const com_pal_vt[];
extern const void *const com_surf_vt[];
extern const void *const com_dd_vt[];

static int32_t dd_CreatePalette(ddo *t, uint32_t flags, dd_pe *e, ddp **pp, void *outer)
{
    (void)t;
    if (!pp || !e || outer) return E_INVALIDARG_;
    if (!(flags & DDPCAPS_8BIT) || (flags & ~(uint32_t)(DDPCAPS_8BIT | DDPCAPS_ALLOW256 | DDPCAPS_INITIALIZE))) {
        unsup("CreatePalette flags", flags);
        return E_NOTIMPL_;
    }
    ddp *p = calloc(1, sizeof *p);
    if (!p) return E_OUTOFMEMORY_;
    p->vt = com_pal_vt;
    p->ref = 1;
    memcpy(p->e, e, sizeof p->e);
    *pp = p;
    return DD_OK;
}

static int32_t dd_CreateSurface(ddo *t, dd_desc *desc, dds **pp, void *outer)
{
    (void)t;
    dd_enter();
    if (!desc || !pp || outer || desc->dwSize != DDSD_V1) return E_INVALIDARG_;
    int primary = 0, w, h;
    lom_pixfmt fmt = LOM_PIX_RGB565;
    uint32_t fl = desc->dwFlags, caps = (fl & DDSD_CAPS) ? desc->caps : 0;
    if (caps & DDSCAPS_PRIMARYSURFACE) {
        if ((caps & ~(uint32_t)DDSCAPS_PRIMARYSURFACE) || (fl & ~(uint32_t)DDSD_CAPS)) {
            unsup("CreateSurface primary caps", caps);
            return E_NOTIMPL_;
        }
        primary = 1;
        w = LOM_SCREEN_W;
        h = LOM_SCREEN_H;
        if (!lom_com_frame) lom_com_frame = lom_surface_create(w, h, LOM_PIX_RGB565);
        if (!lom_com_frame) return E_OUTOFMEMORY_;
    } else {
        if ((fl & (DDSD_WIDTH | DDSD_HEIGHT)) != (DDSD_WIDTH | DDSD_HEIGHT)) return E_INVALIDARG_;
        if (caps & ~(uint32_t)SURFACE_KNOWN_CAPS) {
            unsup("CreateSurface caps", caps);
            return E_NOTIMPL_;
        }
        w = (int)desc->dwWidth;
        h = (int)desc->dwHeight;
        if (w <= 0 || h <= 0 || w > 4096 || h > 4096) return E_INVALIDARG_;
        if (fl & DDSD_PIXELFORMAT) {
            if ((desc->pf.dwFlags & DDPF_PALETTEINDEXED8) && desc->pf.dwRGBBitCount == 8) fmt = LOM_PIX_INDEXED8;
            else if ((desc->pf.dwFlags & DDPF_RGB) && desc->pf.dwRGBBitCount == 16 && desc->pf.dwRBitMask == 0xf800 && desc->pf.dwGBitMask == 0x07e0 && desc->pf.dwBBitMask == 0x001f) fmt = LOM_PIX_RGB565;
            else {
                unsup("CreateSurface pixel format", desc->pf.dwFlags);
                return E_NOTIMPL_;
            }
        }
    }
    dds *d = calloc(1, sizeof *d);
    if (!d) return E_OUTOFMEMORY_;
    d->vt = com_surf_vt;
    d->ref = 1;
    d->primary = primary;
    d->w = w;
    d->h = h;
    if (!primary) {
        d->s = lom_surface_create(w, h, fmt);
        if (!d->s) {
            free(d);
            return E_OUTOFMEMORY_;
        }
        if (fmt == LOM_PIX_INDEXED8) pal_grey(d);
    }
    *pp = d;
    return DD_OK;
}

static int32_t dd_SetCooperativeLevel(ddo *t, void *h, uint32_t flags)
{
    (void)t;
    (void)h;
    if (flags & ~0x1fu) {
        unsup("SetCooperativeLevel", flags);
        return E_INVALIDARG_;
    }
    return DD_OK;
}

static int32_t dd_SetDisplayMode(ddo *t, uint32_t w, uint32_t h, uint32_t bpp)
{
    (void)t;
    if (w != 640 || h != 480 || bpp != 16) {
        unsup("SetDisplayMode", (w << 16) | bpp);
        return DDERR_INVALIDMODE;
    }
    return DD_OK;
}

static int32_t dd_WaitForVerticalBlank(ddo *t, uint32_t flags, void *ev)
{
    (void)t;
    (void)flags;
    (void)ev;
    lom_native_dd_tick();
    return DD_OK;
}

static int cross_format(lom_surface *src, lom_surface *dst)
{
    lom_pixfmt a = lom_surface_format(src), b = lom_surface_format(dst);
    return a != b && !(a == LOM_PIX_INDEXED8 && b == LOM_PIX_RGB565);
}

static int32_t dds_Blt(dds *dst, dd_rect *dr, dds *src, dd_rect *sr, uint32_t flags, dd_bltfx *fx)
{
    dd_enter();
    if (dst->locks > 0 || (src && src->locks > 0)) return DDERR_SURFACEBUSY;
    if (flags & ~(uint32_t)BLT_KNOWN) {
        unsup("Blt flags", flags);
        return E_NOTIMPL_;
    }
    unsigned pf = 0;
    uint32_t klo = 0, khi = 0, fill = 0;
    lom_rect d, s;
    if ((flags & (DDBLT_DDFX | DDBLT_KEYSRCOVERRIDE | DDBLT_COLORFILL)) && (!fx || fx->dwSize != 100)) return E_INVALIDARG_;
    if (flags & DDBLT_DDFX) {
        if (fx->dwDDFX & DDBLTFX_MIRRORLEFTRIGHT) pf |= LOM_BLT_MIRROR_LR;
        if (fx->dwDDFX & DDBLTFX_MIRRORUPDOWN) pf |= LOM_BLT_MIRROR_UD;
    }
    if (flags & DDBLT_KEYSRC) pf |= LOM_BLT_SRCKEY;
    if (flags & DDBLT_KEYSRCOVERRIDE) {
        pf |= LOM_BLT_KEYOVERRIDE;
        klo = fx->ckSrc.lo;
        khi = fx->ckSrc.hi;
    }
    if (flags & DDBLT_COLORFILL) {
        pf |= LOM_BLT_FILL;
        fill = fx->dwFillColor;
    }
    if (dr && !rect_ok(dr)) return DDERR_INVALIDRECT;
    if (sr && !rect_ok(sr)) return DDERR_INVALIDRECT;
    if (dr) to_lr(&d, dr);
    if (sr) to_lr(&s, sr);
    lom_surface *ss = NULL;
    if (!(flags & DDBLT_COLORFILL)) {
        if (!src) return E_INVALIDARG_;
        ss = sf(src);
        if (!ss) return E_INVALIDARG_;
    }
    if (ss && cross_format(ss, sf(dst))) {
        unsup("Blt cross-format", (unsigned)lom_surface_format(ss));
        return DD_OK;
    }
    int rc = lom_blt_ex(sf(dst), dr ? &d : NULL, ss, sr ? &s : NULL, pf, klo, khi, fill);
    if (rc == LOM_OK && dst->primary) primary_written();
    if (rc == LOM_E_UNSUPPORTED) unsup("Blt", pf);
    return hr_of(rc);
}

static int32_t dds_BltFast(dds *dst, uint32_t x, uint32_t y, dds *src, dd_rect *sr, uint32_t trans)
{
    dd_enter();
    if (dst->locks > 0 || (src && src->locks > 0)) return DDERR_SURFACEBUSY;
    if (trans & ~(uint32_t)BF_KNOWN) {
        unsup("BltFast flags", trans);
        return E_NOTIMPL_;
    }
    if (!src) return E_INVALIDARG_;
    if (sr && !rect_ok(sr)) return DDERR_INVALIDRECT;
    lom_surface *ss = sf(src);
    if (cross_format(ss, sf(dst))) {
        unsup("BltFast cross-format", (unsigned)lom_surface_format(ss));
        return DD_OK;
    }
    lom_rect s;
    if (sr) to_lr(&s, sr);
    int rc = lom_blt_fast(sf(dst), (int)x, (int)y, ss, sr ? &s : NULL, (trans & DDBLTFAST_SRCCOLORKEY) ? LOM_BLT_SRCKEY : 0);
    if (rc == LOM_OK && dst->primary) primary_written();
    if (rc == LOM_E_UNSUPPORTED) unsup("BltFast", trans);
    return hr_of(rc);
}

static int32_t dds_Flip(dds *d, dds *target, uint32_t flags)
{
    dd_enter();
    if (flags & ~(uint32_t)DDFLIP_WAIT) {
        unsup("Flip flags", flags);
        return E_NOTIMPL_;
    }
    if (!d->primary || target) return DDERR_NOTFLIPPABLE;
    if (d->locks > 0) return DDERR_SURFACEBUSY;
    primary_written();
    lom_native_dd_tick();
    return DD_OK;
}

static int32_t dds_GetSurfaceDesc(dds *d, dd_desc *o)
{
    if (!o || o->dwSize != DDSD_V1) return E_INVALIDARG_;
    fill_desc(d, o);
    return DD_OK;
}

static int32_t dds_Lock(dds *d, dd_rect *r, dd_desc *o, uint32_t flags, void *ev)
{
    (void)ev;
    dd_enter();
    if (!o || o->dwSize != DDSD_V1) return E_INVALIDARG_;
    if (flags & ~(uint32_t)(DDLOCK_WAIT | DDLOCK_READONLY | DDLOCK_WRITEONLY | DDLOCK_EVENT)) unsup("Lock flags", flags);
    if (r && (r->right < r->left || r->bottom < r->top || r->left < 0 || r->top < 0 || r->right > d->w || r->bottom > d->h)) return E_INVALIDARG_;
    if (d->locks > 0) return DDERR_SURFACEBUSY;
    void *p;
    int pitch;
    lom_surface *s = sf(d);
    lom_surface_lock(s, &p, &pitch);
    fill_desc(d, o);
    o->dwFlags |= DDSD_LPSURFACE;
    int bpp = lom_surface_format(s) == LOM_PIX_INDEXED8 ? 1 : 2;
    void *q = r ? (uint8_t *)p + (size_t)r->top * (size_t)pitch + (size_t)r->left * (size_t)bpp : p;
    o->lpSurface32 = (uint32_t)(uintptr_t)q;
    memcpy((char *)o + DD_LPSURFACE64, &q, sizeof q);
    d->locks++;
    if (d->primary) g_prim_locks = d->locks;
    return DD_OK;
}

static int32_t dds_Unlock(dds *d, void *p)
{
    (void)p;
    if (d->locks <= 0) return DDERR_NOTLOCKED;
    d->locks--;
    if (d->primary) g_prim_locks = d->locks;
    lom_surface_unlock(sf(d));
    if (d->primary) primary_written();
    return DD_OK;
}

static int32_t dds_SetColorKey(dds *d, uint32_t flags, dd_ckey *k)
{
    if (flags != DDCKEY_SRCBLT) {
        unsup("SetColorKey flags", flags);
        return E_NOTIMPL_;
    }
    if (d->primary) return DDERR_NOCOLORKEYHW;
    d->key_on = k != NULL;
    d->key_lo = k ? k->lo : 0;
    d->key_hi = k ? k->hi : 0;
    lom_surface_set_colorkey_range(d->s, k != NULL, d->key_lo, d->key_hi);
    return DD_OK;
}

static int32_t dds_SetPalette(dds *d, ddp *p)
{
    if (d->primary || lom_surface_format(d->s) != LOM_PIX_INDEXED8) {
        unsup("SetPalette non-indexed", 0);
        return E_NOTIMPL_;
    }
    pal_detach(d);
    d->pal = p;
    if (p) {
        d->pal_next = p->attached;
        p->attached = d;
        pal_apply(p, d);
    } else {
        pal_grey(d);
    }
    return DD_OK;
}

static int32_t dds_GetPixelFormat(dds *d, void *o)
{
    dd_desc t;
    if (!o) return E_INVALIDARG_;
    fill_desc(d, &t);
    memcpy(o, &t.pf, sizeof t.pf);
    return DD_OK;
}

static int32_t dds_GetPalette(dds *d, ddp **pp)
{
    if (!pp) return E_INVALIDARG_;
    *pp = d->pal;
    if (!d->pal) return DDERR_NOPALETTEATTACHED;
    INC(&d->pal->ref);
    return DD_OK;
}

static int32_t ddp_SetEntries(ddp *p, uint32_t flags, uint32_t start, uint32_t n, dd_pe *e)
{
    if (flags || start > 256 || n > 256 - start || !e) return E_INVALIDARG_;
    memcpy(p->e + start, e, n * sizeof *e);
    for (dds *d = p->attached; d; d = d->pal_next) pal_apply(p, d);
    return DD_OK;
}

static int32_t ddp_GetEntries(ddp *p, uint32_t flags, uint32_t start, uint32_t n, dd_pe *e)
{
    if (flags || start > 256 || n > 256 - start || !e) return E_INVALIDARG_;
    memcpy(e, p->e + start, n * sizeof *e);
    return DD_OK;
}

STUB(dds_AddAttachedSurface, 2, A2)
static int32_t dds_AddOverlayDirtyRect(void *a, uint32_t b)
{
    (void)a;
    void *bt[6];
    int n = backtrace(bt, 6);
    char **sy = backtrace_symbols(bt, n);
    for (int i = 0; sy && i < n; i++) lom_log(LOM_LOG_WARN, "overlay-dirty-rect b=%08x frame %d %s", b, i, sy[i]);
    free(sy);
    return E_NOTIMPL_;
}
STUB(dds_BltBatch, 4, A4)
STUB(dds_DeleteAttachedSurface, 3, A3)
STUB(dds_EnumAttachedSurfaces, 3, A3)
STUB(dds_EnumOverlayZOrders, 4, A4)
STUB(dds_GetAttachedSurface, 3, A3)
STUB(dds_GetBltStatus, 2, A2)
STUB(dds_GetCaps, 2, A2)
STUB(dds_GetClipper, 2, A2)
STUB(dds_GetColorKey, 3, A3)
STUB(dds_GetDC, 2, A2)
STUB(dds_GetFlipStatus, 2, A2)
STUB(dds_GetOverlayPosition, 3, A3)
STUB(dds_Initialize, 3, A3)
STUB(dds_ReleaseDC, 2, A2)
STUB(dds_SetClipper, 2, A2)
STUB(dds_SetOverlayPosition, 3, A3)
STUB(dds_UpdateOverlay, 6, A6)
STUB(dds_UpdateOverlayDisplayList, 3, A3)
STUB(dds_UpdateOverlayZOrder, 3, A3)
STUB(ddp_GetCaps, 2, A2)
STUB(ddp_Initialize, 4, A4)

const void *const com_dd_vt[23] = {V(qi_none), V(ref_add), V(ddo_release), V(ok1), V(dd_CreateClipper), V(dd_CreatePalette), V(dd_CreateSurface), V(dd_DuplicateSurface),
    V(dd_EnumDisplayModes), V(dd_EnumSurfaces), V(dd_FlipToGDISurface), V(dd_GetCaps), V(dd_GetDisplayMode), V(dd_GetFourCCCodes), V(dd_GetGDISurface),
    V(dd_GetMonitorFrequency), V(dd_GetScanLine), V(dd_GetVerticalBlankStatus), V(dd_Initialize), V(ok1), V(dd_SetCooperativeLevel), V(dd_SetDisplayMode),
    V(dd_WaitForVerticalBlank)};
const void *const com_surf_vt[36] = {V(qi_none), V(ref_add), V(dds_release), V(dds_AddAttachedSurface), V(dds_AddOverlayDirtyRect), V(dds_Blt), V(dds_BltBatch),
    V(dds_BltFast), V(dds_DeleteAttachedSurface), V(dds_EnumAttachedSurfaces), V(dds_EnumOverlayZOrders), V(dds_Flip), V(dds_GetAttachedSurface),
    V(dds_GetBltStatus), V(dds_GetCaps), V(dds_GetClipper), V(dds_GetColorKey), V(dds_GetDC), V(dds_GetFlipStatus), V(dds_GetOverlayPosition),
    V(dds_GetPalette), V(dds_GetPixelFormat), V(dds_GetSurfaceDesc), V(dds_Initialize), V(ok1), V(dds_Lock), V(dds_ReleaseDC), V(ok1), V(dds_SetClipper),
    V(dds_SetColorKey), V(dds_SetOverlayPosition), V(dds_SetPalette), V(dds_Unlock), V(dds_UpdateOverlay), V(dds_UpdateOverlayDisplayList),
    V(dds_UpdateOverlayZOrder)};
const void *const com_pal_vt[7] = {V(qi_none), V(ref_add), V(ddp_release), V(ddp_GetCaps), V(ddp_GetEntries), V(ddp_Initialize), V(ddp_SetEntries)};

int32_t lom_native_DirectDrawCreate(void *guid, void **out, void *outer)
{
    if (!out || (uint32_t)(uintptr_t)outer) return E_INVALIDARG_;
    *out = NULL;
    if ((uint32_t)(uintptr_t)guid) {
        unsup("DirectDrawCreate guid", 0);
        return E_NOTIMPL_;
    }
    ddo *o = calloc(1, sizeof *o);
    if (!o) return E_OUTOFMEMORY_;
    o->vt = com_dd_vt;
    o->ref = 1;
    lom_game_host_flush = lom_native_dd_flush;
    const char *ms = getenv("LOM_PRESENT_MS");
    if (ms && ms[0]) g_present_ms = (uint32_t)strtoul(ms, NULL, 10);
    *out = o;
    return DD_OK;
}

