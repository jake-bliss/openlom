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
#include "lom_native.h"

#define DDSD_V1 0x6c
#define DD_LPSURFACE64 0x28
#define CAPS_PRIMARY 0x8a00u
#define CAPS_OFFSCREEN 0x840u

enum {
    DD_OK = 0,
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

enum {
    E_FAIL_ = (int32_t)0x80004005, E_NOINTERFACE_ = (int32_t)0x80004002, E_NOTIMPL_ = (int32_t)0x80004001, E_POINTER_ = (int32_t)0x80004003,
    E_INVALIDARG_ = (int32_t)0x80070057, E_OUTOFMEMORY_ = (int32_t)0x8007000e, CLASS_E_NOAGGREGATION_ = (int32_t)0x80040110,
    DDERR_INVALIDMODE = (int32_t)0x88760078, DDERR_INVALIDRECT = (int32_t)0x88760096, DDERR_NOCOLORKEYHW = (int32_t)0x887600dc,
    DDERR_SURFACEBUSY = (int32_t)0x887601ae, DDERR_NOPALETTEATTACHED = (int32_t)0x8876023c, DDERR_NOTFLIPPABLE = (int32_t)0x88760246,
    DDERR_NOTLOCKED = (int32_t)0x88760248,
    DSERR_CONTROLUNAVAIL = (int32_t)0x8878001e, DSERR_INVALIDCALL = (int32_t)0x88780032, DSERR_PRIOLEVELNEEDED = (int32_t)0x88780046,
    DSERR_NODRIVER = (int32_t)0x88780078, DSERR_ALREADYINITIALIZED = (int32_t)0x88780082
};

enum {
    DSCAPS_ALL = 0x1 | 0x2 | 0x4 | 0x8 | 0x10 | 0x100 | 0x200 | 0x400 | 0x800,
    DSBCAPS_PRIMARYBUFFER = 1, DSBCAPS_LOCSOFTWARE = 8, DSBCAPS_CTRLFREQUENCY = 0x20, DSBCAPS_CTRLPAN = 0x40, DSBCAPS_CTRLVOLUME = 0x80, DSBCAPS_GLOBALFOCUS = 0x8000,
    DSBSTATUS_PLAYING = 1, DSBSTATUS_LOOPING = 4, DSBLOCK_FROMWRITECURSOR = 1, DSBLOCK_ENTIREBUFFER = 2, DSBPLAY_LOOPING = 1,
    DSSCL_NORMAL = 1, DSSCL_PRIORITY = 2, DSSPEAKER_STEREO = 4, WAVE_FORMAT_PCM = 1
};

#define DEVICE_RATE 44100u
#define DEVICE_CHANNELS 2u
#define DSB_MIN_BYTES 4u
#define DSB_MAX_BYTES 0x0fffffffu
#define PRIM_MIN_RATE 4000u
#define PRIM_MAX_RATE 96000u
#define DSBD_V1_32 0x14u
#define DSBD_V1_64 0x18u
#define MAGIC_DS 0x31534454u
#define MAGIC_DSB 0x31425344u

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
typedef struct { uint32_t size, flags, bytes, reserved; const void *fmt; } ds_desc;
typedef struct __attribute__((packed)) { uint16_t tag, ch; uint32_t sr, avg; uint16_t align, bits, cb; } ds_wfx;
typedef struct { uint32_t size, flags, bytes, unlock_rate, cpu; } ds_caps;

_Static_assert(sizeof(dd_desc) == DDSD_V1 && offsetof(dd_desc, lpSurface32) == 0x24 && offsetof(dd_desc, ckSrcBlt) == 0x40 && offsetof(dd_desc, pf) == 0x48 && offsetof(dd_desc, caps) == 0x68, "dd_desc");
_Static_assert(sizeof(dd_bltfx) == 100 && offsetof(dd_bltfx, dwFillColor) == 0x50 && offsetof(dd_bltfx, ckSrc) == 0x5c, "dd_bltfx");
_Static_assert(sizeof(dd_rect) == 16 && sizeof(dd_pe) == 4 && sizeof(ds_wfx) == 18 && sizeof(ds_caps) == 20, "small structs");
_Static_assert(DD_LPSURFACE64 >= offsetof(dd_desc, ckDestOverlay) && DD_LPSURFACE64 + 8 <= offsetof(dd_desc, ckSrcOverlay), "lpSurface64 slot");
_Static_assert(offsetof(ds_desc, fmt) == 0x10 && sizeof(ds_desc) == DSBD_V1_64, "ds_desc");

typedef struct dds dds;
typedef struct ddp ddp;
typedef struct { const void *const *vt; int32_t ref; } ddo;
struct ddp {
    const void *const *vt;
    int32_t ref;
    dd_pe e[256];
    dds *att[16];
};
struct dds {
    const void *const *vt;
    int32_t ref;
    lom_surface *s;
    int primary, w, h, locks, key_on;
    uint32_t key_lo, key_hi;
    ddp *pal;
};

static lom_surface *g_frame;
static int32_t g_dirty;
static uint32_t g_last_present;
static uintptr_t g_owner;
static int32_t g_prim_locks;
static uint32_t g_present_ms = 100;
static int g_nowin;

#define INC(p) __atomic_add_fetch((p), 1, __ATOMIC_SEQ_CST)
#define DEC(p) __atomic_sub_fetch((p), 1, __ATOMIC_SEQ_CST)

static int env_on(const char *n)
{
    const char *v = getenv(n);
    return v && v[0] && v[0] != '0';
}

static int env_is(const char *n, const char *want)
{
    const char *v = getenv(n);
    return v && !strcasecmp(v, want);
}

static int headless(void) { return env_on("LOM_T3_HEADLESS") || env_is("SDL_VIDEODRIVER", "dummy") || env_is("SDL_VIDEO_DRIVER", "dummy"); }

static void unsup(const char *what, unsigned v) { lom_log(LOM_LOG_WARN, "com unsupported %s %08x", what, v); }

static uintptr_t self_id(void) { return (uintptr_t)pthread_self(); }

static int window_elapsed(void) { return (uint32_t)(lom_ticks_peek() - g_last_present) >= g_present_ms; }

static uint16_t g_shown[640 * 480];
static int g_traced;

static void stale_trace(const char *name)
{
    int pitch = lom_surface_pitch(g_frame);
    const uint8_t *p = lom_surface_pixels(g_frame);
    unsigned stale = 0;
    int x0 = 640, y0 = 480, x1 = 0, y1 = 0;
    for (int y = 0; y < 480; y++) {
        const uint16_t *r = (const uint16_t *)(p + (size_t)y * (size_t)pitch);
        for (int x = 0; x < 640; x++) {
            if (r[x] == g_shown[y * 640 + x]) continue;
            stale++;
            if (x < x0) x0 = x;
            if (x > x1) x1 = x;
            if (y < y0) y0 = y;
            if (y > y1) y1 = y;
        }
    }
    fprintf(stderr, "shot %s stale %u dirty %d age %u box %d %d %d %d\n", name, stale, g_dirty,
            (unsigned)((uint32_t)lom_ticks_peek() - g_last_present), x0, y0, x1, y1);
}

static void present_trace(const char *site)
{
    static uint16_t b[640 * 480];
    static unsigned n;
    int pitch = lom_surface_pitch(g_frame);
    const uint8_t *p = lom_surface_pixels(g_frame);
    unsigned changed = 0, revert = 0;
    int x0 = 640, y0 = 480, x1 = 0, y1 = 0;
    for (int y = 0; y < 480; y++) {
        const uint16_t *r = (const uint16_t *)(p + (size_t)y * (size_t)pitch);
        for (int x = 0; x < 640; x++) {
            int i = y * 640 + x;
            if (r[x] != g_shown[i]) {
                changed++;
                if (r[x] == b[i]) {
                    revert++;
                    if (x < x0) x0 = x;
                    if (x > x1) x1 = x;
                    if (y < y0) y0 = y;
                    if (y > y1) y1 = y;
                }
            }
            b[i] = g_shown[i];
            g_shown[i] = r[x];
        }
    }
    g_traced = 1;
    fprintf(stderr, "present %u %u %s changed %u revert %u box %d %d %d %d\n", ++n, (unsigned)lom_ticks_peek(), site, changed, revert, x0, y0, x1, y1);
}

void lom_native_dd_pace(void)
{
    if ((uint32_t)(lom_ticks_peek() - g_last_present) >= 16) lom_native_dd_tick();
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

static void show_frame(const void *from)
{
    if (getenv("LOM_PRESENT_TRACE")) {
        Dl_info di;
        present_trace(dladdr(from, &di) && di.dli_sname ? di.dli_sname : "?");
    }
    if (lom_gfx_ensure(headless() != 0, !env_on("LOM_T4_LINEAR")) == LOM_OK) lom_present(g_frame);
    else if (!g_nowin) {
        g_nowin = 1;
        unsup("present-no-window", 0);
    }
    lom_trail_presented();
}

void lom_native_dd_tick(void)
{
    if (!g_frame || !__atomic_exchange_n(&g_dirty, 0, __ATOMIC_SEQ_CST)) return;
    g_last_present = lom_ticks_peek();
    show_frame(__builtin_return_address(0));
}

static void flush_due(int force)
{
    if (!g_frame || !g_dirty || g_owner != self_id()) return;
    if (force && g_prim_locks > 0) return;
    if (!force && !window_elapsed()) return;
    lom_native_dd_tick();
}

void lom_native_dd_flush(int force) { flush_due(force); }

__attribute__((disable_tail_calls)) void lom_native_dd_closing(void)
{
    if (!g_frame || !g_dirty || g_owner != self_id() || g_prim_locks > 0) return;
    show_frame((const void *)lom_native_dd_closing);
}

static void dd_enter(void) { flush_due(0); }

static uint32_t crc_tab[256];

static uint32_t crc32_buf(uint32_t c, const uint8_t *b, size_t n)
{
    if (!crc_tab[1])
        for (uint32_t i = 0; i < 256; i++) {
            uint32_t v = i;
            for (int k = 0; k < 8; k++) v = (v & 1) ? 0xedb88320u ^ (v >> 1) : v >> 1;
            crc_tab[i] = v;
        }
    c = ~c;
    while (n--) c = crc_tab[(c ^ *b++) & 255] ^ (c >> 8);
    return ~c;
}

static void put32(uint8_t *p, uint32_t v)
{
    p[0] = (uint8_t)(v >> 24);
    p[1] = (uint8_t)(v >> 16);
    p[2] = (uint8_t)(v >> 8);
    p[3] = (uint8_t)v;
}

static void png_chunk(FILE *f, const char *type, const uint8_t *d, uint32_t n)
{
    uint8_t h[8];
    put32(h, n);
    memcpy(h + 4, type, 4);
    fwrite(h, 1, 8, f);
    if (n) fwrite(d, 1, n, f);
    uint32_t c = crc32_buf(0, (const uint8_t *)type, 4);
    if (n) c = crc32_buf(c, d, n);
    uint8_t t[4];
    put32(t, c);
    fwrite(t, 1, 4, f);
}

static int write_png_rgb(const char *path, const uint8_t *rgb, int w, int h)
{
    size_t row = (size_t)w * 3 + 1, raw = row * (size_t)h;
    uint8_t *z = malloc(raw + (raw / 65535 + 2) * 5 + 8);
    uint8_t *im = malloc(raw);
    if (!z || !im) {
        free(z);
        free(im);
        return -1;
    }
    for (int y = 0; y < h; y++) {
        im[(size_t)y * row] = 0;
        memcpy(im + (size_t)y * row + 1, rgb + (size_t)y * (size_t)w * 3, (size_t)w * 3);
    }
    size_t zn = 0;
    z[zn++] = 0x78;
    z[zn++] = 1;
    uint32_t a = 1, b = 0;
    for (size_t i = 0; i < raw; i++) {
        a = (a + im[i]) % 65521;
        b = (b + a) % 65521;
    }
    for (size_t off = 0; off < raw;) {
        size_t n = raw - off > 65535 ? 65535 : raw - off;
        z[zn++] = off + n == raw;
        z[zn++] = (uint8_t)n;
        z[zn++] = (uint8_t)(n >> 8);
        z[zn++] = (uint8_t)~n;
        z[zn++] = (uint8_t)(~n >> 8);
        memcpy(z + zn, im + off, n);
        zn += n;
        off += n;
    }
    put32(z + zn, (b << 16) | a);
    zn += 4;
    FILE *f = fopen(path, "wb");
    if (!f) {
        free(z);
        free(im);
        return -1;
    }
    static const uint8_t sig[8] = {0x89, 'P', 'N', 'G', 13, 10, 26, 10};
    fwrite(sig, 1, 8, f);
    uint8_t ih[13];
    put32(ih, (uint32_t)w);
    put32(ih + 4, (uint32_t)h);
    ih[8] = 8;
    ih[9] = 2;
    ih[10] = ih[11] = ih[12] = 0;
    png_chunk(f, "IHDR", ih, 13);
    png_chunk(f, "IDAT", z, (uint32_t)zn);
    png_chunk(f, "IEND", NULL, 0);
    fclose(f);
    free(z);
    free(im);
    return 0;
}

static const char *g_shot_name;

static void dump_frame(const char *tag)
{
    const char *dir = getenv("LOM_DUMP_FRAMES");
    if (!dir || !dir[0] || !g_frame) return;
    const char *pre = getenv("LOM_DUMP_PREFIX");
    char path[1024];
    if (g_shot_name)
        snprintf(path, sizeof path, "%s/%s.png", dir, g_shot_name);
    else
        snprintf(path, sizeof path, "%s/%s-%s.png", dir, pre && pre[0] ? pre : "frame", tag);
    int w, h;
    lom_surface_size(g_frame, &w, &h);
    if (lom_surface_format(g_frame) != LOM_PIX_RGB565) {
        fprintf(stderr, "frame dump %s: skipped, frame format %d is not RGB565\n", tag, (int)lom_surface_format(g_frame));
        return;
    }
    const uint8_t *p = lom_surface_pixels(g_frame);
    int pitch = lom_surface_pitch(g_frame);
    uint8_t *rgb = malloc((size_t)w * (size_t)h * 3);
    unsigned char *seen = calloc(65536 / 8, 1);
    if (!rgb || !seen) {
        free(rgb);
        free(seen);
        return;
    }
    const uint32_t rm = 0xf800, gm = 0x07e0, bm = 0x001f;
    size_t nonblack = 0, distinct = 0;
    for (int y = 0; y < h; y++) {
        const uint16_t *r = (const uint16_t *)(p + (size_t)y * (size_t)pitch);
        for (int x = 0; x < w; x++) {
            uint32_t v = r[x];
            uint32_t rr = (v & rm) >> 11, gg = (v & gm) >> 5, bb = v & bm;
            uint8_t *o = rgb + ((size_t)y * (size_t)w + (size_t)x) * 3;
            o[0] = (uint8_t)((rr << 3) | (rr >> 2));
            o[1] = (uint8_t)((gg << 2) | (gg >> 4));
            o[2] = (uint8_t)((bb << 3) | (bb >> 2));
            if (v) nonblack++;
            if (!(seen[v >> 3] & (1u << (v & 7)))) {
                seen[v >> 3] |= (unsigned char)(1u << (v & 7));
                distinct++;
            }
        }
    }
    int rc = write_png_rgb(path, rgb, w, h);
    fprintf(stderr, "frame dump %s: %s rc=%d %dx%d nonblack %.2f%% (%zu of %zu) distinct colours %zu\n", tag, path, rc, w, h,
            100.0 * (double)nonblack / ((double)w * (double)h), nonblack, (size_t)w * (size_t)h, distinct);
    free(rgb);
    free(seen);
}

static int g_dump_first, g_dump_last_done;
static unsigned long g_flips;
static double g_flip_t0;
static int g_dump_seq;

static double mono_now(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (double)ts.tv_sec + (double)ts.tv_nsec / 1e9;
}

static void dump_last(void)
{
    if (g_dump_last_done) return;
    g_dump_last_done = 1;
    dump_frame("last");
    double dt = g_flips ? mono_now() - g_flip_t0 : 0;
    fprintf(stderr, "frame stats: flips %lu in %.1fs (%.1f/s), distinct dumped %d\n", g_flips, dt, dt > 0 ? (double)g_flips / dt : 0.0, g_dump_seq);
    fflush(stderr);
}

static void on_term(int sig)
{
    (void)sig;
    if (g_dump_first) dump_last();
    _exit(143);
}

void lom_native_shot(const char *name)
{
    g_shot_name = name;
    if (g_traced) stale_trace(name);
    dump_frame("shot");
    g_shot_name = 0;
}

void lom_dump_frames_crash(void) { if (g_dump_first) dump_last(); }

static uint64_t g_dump_hash;

static void dump_distinct(void)
{
    if (!g_frame || !getenv("LOM_DUMP_FRAMES")) return;
    const char *mx = getenv("LOM_DUMP_MAX");
    if (g_dump_seq >= (mx && mx[0] ? atoi(mx) : 20)) return;
    if (lom_surface_format(g_frame) != LOM_PIX_RGB565) return;
    int w, h;
    lom_surface_size(g_frame, &w, &h);
    const uint8_t *p = lom_surface_pixels(g_frame);
    int pitch = lom_surface_pitch(g_frame);
    uint64_t hv = 1469598103934665603ull;
    for (int y = 0; y < h; y++) {
        const uint8_t *r = p + (size_t)y * (size_t)pitch;
        for (int x = 0; x < w * 2; x += 2) {
            hv ^= (uint64_t)r[x] | ((uint64_t)r[x + 1] << 8);
            hv *= 1099511628211ull;
        }
    }
    if (hv == g_dump_hash && g_dump_seq > 0) return;
    g_dump_hash = hv;
    char tag[16];
    snprintf(tag, sizeof tag, "f%02d", g_dump_seq++);
    dump_frame(tag);
}

static void primary_written(void)
{
    if (!g_dump_first && g_frame && getenv("LOM_DUMP_FRAMES")) {
        g_dump_first = 1;
        g_flip_t0 = mono_now();
        dump_frame("first");
        atexit(dump_last);
        signal(SIGTERM, on_term);
    }
    g_flips++;
    dump_distinct();
    __atomic_store_n(&g_dirty, 1, __ATOMIC_SEQ_CST);
    if (!g_owner) g_owner = self_id();
    if (window_elapsed()) lom_native_dd_tick();
}

void lom_native_dd_screen_fill(int left, int top, int right, int bottom, uint16_t rgb565)
{
    lom_rect r = {left, top, right - left, bottom - top};
    if (g_frame && r.w > 0 && r.h > 0) lom_surface_fill(g_frame, &r, rgb565);
}

void lom_native_dd_screen_written(void)
{
    if (g_frame) primary_written();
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

static lom_surface *sf(dds *d) { return d->primary ? g_frame : d->s; }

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

static uint32_t ddp_release(ddp *p)
{
    int32_t r = DEC(&p->ref);
    if (r == 0) {
        for (int i = 0; i < 16; i++)
            if (p->att[i]) p->att[i]->pal = NULL;
        free(p);
    }
    return (uint32_t)r;
}

static uint32_t dds_release(dds *d)
{
    int32_t r = DEC(&d->ref);
    if (r == 0) {
        if (d->pal)
            for (int i = 0; i < 16; i++)
                if (d->pal->att[i] == d) d->pal->att[i] = NULL;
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
        if (!g_frame) g_frame = lom_surface_create(w, h, LOM_PIX_RGB565);
        if (!g_frame) return E_OUTOFMEMORY_;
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
    if (d->pal)
        for (int i = 0; i < 16; i++)
            if (d->pal->att[i] == d) d->pal->att[i] = NULL;
    d->pal = p;
    if (p) {
        for (int i = 0; i < 16; i++)
            if (!p->att[i]) {
                p->att[i] = d;
                break;
            }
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
    for (int i = 0; i < 16; i++)
        if (p->att[i]) pal_apply(p, p->att[i]);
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

#define V(x) ((const void *)(x))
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

typedef struct {
    const void *const *vt;
    int32_t ref;
    uint32_t magic;
    uint32_t level;
} ds_t;

typedef struct {
    const void *const *vt;
    int32_t ref;
    uint32_t magic, flags;
    lom_voice *v;
    ds_wfx fmt;
} dsb_t;

extern const void *const com_ds_vt[];
extern const void *const com_dsb_vt[];

static int audio_up(void)
{
    if (headless() && !getenv("SDL_AUDIO_DRIVER")) setenv("SDL_AUDIO_DRIVER", "dummy", 0);
    return lom_audio_open(DEVICE_RATE, (uint16_t)DEVICE_CHANNELS) == LOM_OK;
}

static dsb_t *dsb_of(void *p)
{
    dsb_t *b = p;
    return b && ((uintptr_t)b % sizeof(void *)) == 0 && b->magic == MAGIC_DSB ? b : NULL;
}

static int guid_is(const void *g, uint32_t d1, uint16_t d2, uint16_t d3, const uint8_t d4[8])
{
    uint8_t w[16] = {(uint8_t)d1, (uint8_t)(d1 >> 8), (uint8_t)(d1 >> 16), (uint8_t)(d1 >> 24), (uint8_t)d2, (uint8_t)(d2 >> 8), (uint8_t)d3, (uint8_t)(d3 >> 8)};
    memcpy(w + 8, d4, 8);
    return g && !memcmp(g, w, 16);
}

static const uint8_t k_unk4[8] = {0xc0, 0, 0, 0, 0, 0, 0, 0x46};
static const uint8_t k_ds4[8] = {0xa5, 0x21, 0, 0x20, 0xaf, 0x0b, 0xe5, 0x60};
static const uint8_t k_dev4[8] = {0xaa, 0xf1, 0x4d, 0xda, 0x8f, 0x2b, 0x5c, 0x03};

static int is_unknown(const void *r) { return guid_is(r, 0, 0, 0, k_unk4); }
static int is_ds(const void *r) { return guid_is(r, 0x279afa83, 0x4981, 0x11ce, k_ds4); }
static int is_dsb(const void *r) { return guid_is(r, 0x279afa85, 0x4981, 0x11ce, k_ds4); }

static int32_t ds_QueryInterface(ds_t *t, const void *riid, void **out)
{
    if (!out) return E_POINTER_;
    *out = NULL;
    if (is_unknown(riid) || is_ds(riid)) {
        INC(&t->ref);
        *out = t;
        return DD_OK;
    }
    return E_NOINTERFACE_;
}

static uint32_t ds_AddRef(ds_t *t) { return (uint32_t)INC(&t->ref); }

static uint32_t ds_Release(ds_t *t)
{
    int32_t r = DEC(&t->ref);
    if (r == 0) {
        t->magic = 0;
        lom_free(t);
    }
    return (uint32_t)r;
}

static int32_t make_buffer(uint32_t flags, const ds_wfx *f, lom_voice *v, void **out)
{
    dsb_t *b = lom_alloc(sizeof *b, true);
    if (!b) {
        lom_voice_release(v);
        return E_OUTOFMEMORY_;
    }
    b->vt = com_dsb_vt;
    b->ref = 1;
    b->magic = MAGIC_DSB;
    b->flags = flags;
    b->v = v;
    b->fmt = *f;
    *out = b;
    return DD_OK;
}

static int32_t ds_CreateSoundBuffer(ds_t *t, const ds_desc *d, void **out, void *outer)
{
    (void)t;
    if (outer) return CLASS_E_NOAGGREGATION_;
    if (!out) return E_INVALIDARG_;
    *out = NULL;
    if (!d || (d->size != DSBD_V1_32 && d->size != DSBD_V1_64)) return E_INVALIDARG_;
    if (d->flags & DSBCAPS_PRIMARYBUFFER) return E_NOTIMPL_;
    const ds_wfx *f = d->fmt;
    if (!f) return E_INVALIDARG_;
    if (d->bytes < DSB_MIN_BYTES || d->bytes > DSB_MAX_BYTES) return E_INVALIDARG_;
    if (f->tag != WAVE_FORMAT_PCM) return E_NOTIMPL_;
    if (f->ch < 1 || f->ch > 2 || (f->bits != 8 && f->bits != 16)) return E_INVALIDARG_;
    if (f->align != f->ch * f->bits / 8 || f->sr < PRIM_MIN_RATE || f->sr > PRIM_MAX_RATE) return E_INVALIDARG_;
    lom_audio_fmt lf = {f->sr, f->ch, f->bits};
    lom_voice *v = lom_voice_create(&lf, d->bytes);
    if (!v) return E_OUTOFMEMORY_;
    lom_voice_set_global_focus(v, (d->flags & DSBCAPS_GLOBALFOCUS) != 0);
    ds_wfx w = *f;
    w.cb = 0;
    return make_buffer(d->flags & ~(uint32_t)DSBCAPS_PRIMARYBUFFER, &w, v, out);
}

static int32_t ds_GetCaps(ds_t *t, uint32_t *c)
{
    (void)t;
    if (!c || c[0] != 96) return E_INVALIDARG_;
    memset(c + 1, 0, 96 - 4);
    c[1] = DSCAPS_ALL;
    c[2] = PRIM_MIN_RATE;
    c[3] = PRIM_MAX_RATE;
    return DD_OK;
}

static int32_t ds_DuplicateSoundBuffer(ds_t *t, void *src, void **out)
{
    (void)t;
    if (!out) return E_INVALIDARG_;
    *out = NULL;
    dsb_t *s = dsb_of(src);
    if (!s) return E_INVALIDARG_;
    lom_voice *v = lom_voice_duplicate(s->v);
    if (!v) return E_OUTOFMEMORY_;
    return make_buffer(s->flags, &s->fmt, v, out);
}

static int32_t ds_SetCooperativeLevel(ds_t *t, void *w, uint32_t level)
{
    (void)w;
    t->level = level;
    return DD_OK;
}

static int32_t ds_Compact(ds_t *t) { return t->level < DSSCL_PRIORITY ? DSERR_PRIOLEVELNEEDED : DD_OK; }

static int32_t ds_GetSpeakerConfig(ds_t *t, uint32_t *c)
{
    (void)t;
    if (!c) return E_INVALIDARG_;
    *c = DSSPEAKER_STEREO;
    return DD_OK;
}

static int32_t ds_SetSpeakerConfig(ds_t *t, uint32_t c)
{
    (void)t;
    (void)c;
    return DD_OK;
}

static int32_t ds_Initialize(ds_t *t, const void *g)
{
    (void)t;
    (void)g;
    return DSERR_ALREADYINITIALIZED;
}

const void *const com_ds_vt[11] = {V(ds_QueryInterface), V(ds_AddRef), V(ds_Release), V(ds_CreateSoundBuffer), V(ds_GetCaps), V(ds_DuplicateSoundBuffer),
    V(ds_SetCooperativeLevel), V(ds_Compact), V(ds_GetSpeakerConfig), V(ds_SetSpeakerConfig), V(ds_Initialize)};

static int32_t b_QueryInterface(dsb_t *t, const void *riid, void **out)
{
    if (!out) return E_POINTER_;
    *out = NULL;
    if (is_unknown(riid) || is_dsb(riid)) {
        INC(&t->ref);
        *out = t;
        return DD_OK;
    }
    return E_NOINTERFACE_;
}

static uint32_t b_AddRef(dsb_t *t) { return (uint32_t)INC(&t->ref); }

static uint32_t b_Release(dsb_t *b)
{
    int32_t r = DEC(&b->ref);
    if (r == 0) {
        b->magic = 0;
        lom_voice_release(b->v);
        lom_free(b);
    }
    return (uint32_t)r;
}

static int32_t b_GetCaps(dsb_t *b, ds_caps *c)
{
    if (!c || c->size != sizeof *c) return E_INVALIDARG_;
    c->flags = b->flags | DSBCAPS_LOCSOFTWARE;
    c->bytes = lom_voice_bytes(b->v);
    c->unlock_rate = 0;
    c->cpu = 0;
    return DD_OK;
}

static int32_t b_GetCurrentPosition(dsb_t *b, uint32_t *play, uint32_t *write)
{
    uint32_t p, w;
    lom_voice_position(b->v, &p, &w);
    if (play) *play = p;
    if (write) *write = w;
    return DD_OK;
}

static int32_t b_GetFormat(dsb_t *b, ds_wfx *f, uint32_t size, uint32_t *written)
{
    if (!f && !written) return E_INVALIDARG_;
    uint32_t n = sizeof(ds_wfx);
    if (f) {
        if (size < 16) return E_INVALIDARG_;
        if (size < n) n = size;
        memcpy(f, &b->fmt, n);
    }
    if (written) *written = n;
    return DD_OK;
}

static int32_t b_GetVolume(dsb_t *b, int32_t *v)
{
    if (!v) return E_INVALIDARG_;
    if (!(b->flags & DSBCAPS_CTRLVOLUME)) return DSERR_CONTROLUNAVAIL;
    *v = lom_voice_volume_mdb(b->v);
    return DD_OK;
}

static int32_t b_GetPan(dsb_t *b, int32_t *p)
{
    if (!p) return E_INVALIDARG_;
    if (!(b->flags & DSBCAPS_CTRLPAN)) return DSERR_CONTROLUNAVAIL;
    *p = lom_voice_pan(b->v);
    return DD_OK;
}

static int32_t b_GetFrequency(dsb_t *b, uint32_t *f)
{
    if (!f) return E_INVALIDARG_;
    *f = lom_voice_frequency(b->v);
    return DD_OK;
}

static int32_t b_GetStatus(dsb_t *b, uint32_t *s)
{
    if (!s) return E_INVALIDARG_;
    uint32_t st = lom_voice_status(b->v);
    *s = (st & LOM_STATUS_PLAYING ? DSBSTATUS_PLAYING : 0) | (st & LOM_STATUS_LOOPING ? DSBSTATUS_LOOPING : 0);
    return DD_OK;
}

static int32_t b_Initialize(dsb_t *b, void *ds, const ds_desc *d)
{
    (void)b;
    (void)ds;
    (void)d;
    return DSERR_ALREADYINITIALIZED;
}

static int32_t b_Lock(dsb_t *b, uint32_t off, uint32_t len, void **p1, uint32_t *n1, void **p2, uint32_t *n2, uint32_t flags)
{
    if (p1) *p1 = NULL;
    if (n1) *n1 = 0;
    if (p2) *p2 = NULL;
    if (n2) *n2 = 0;
    if (!p1 || !n1) return E_INVALIDARG_;
    if (flags & ~(uint32_t)(DSBLOCK_FROMWRITECURSOR | DSBLOCK_ENTIREBUFFER)) return E_INVALIDARG_;
    if (flags & DSBLOCK_FROMWRITECURSOR) {
        uint32_t w;
        lom_voice_position(b->v, NULL, &w);
        off = w;
    }
    if (flags & DSBLOCK_ENTIREBUFFER) len = lom_voice_bytes(b->v);
    uint32_t a = 0, c = 0;
    void *q2 = NULL;
    if (lom_voice_lock(b->v, off, len, p1, &a, &q2, &c) != LOM_OK) {
        *p1 = NULL;
        *n1 = 0;
        return E_INVALIDARG_;
    }
    *n1 = a;
    if (p2) *p2 = q2;
    if (n2) *n2 = c;
    return DD_OK;
}

static int32_t b_Play(dsb_t *b, uint32_t r1, uint32_t prio, uint32_t flags)
{
    (void)r1;
    (void)prio;
    return lom_voice_play(b->v, flags & DSBPLAY_LOOPING ? LOM_VOICE_LOOP : 0) == LOM_OK ? DD_OK : E_INVALIDARG_;
}

static int32_t b_SetCurrentPosition(dsb_t *b, uint32_t pos) { return lom_voice_set_position(b->v, pos) == LOM_OK ? DD_OK : E_INVALIDARG_; }

static int32_t b_SetFormat(dsb_t *b, const ds_wfx *f)
{
    (void)b;
    (void)f;
    return DSERR_INVALIDCALL;
}

static int32_t b_SetVolume(dsb_t *b, int32_t v)
{
    if (!(b->flags & DSBCAPS_CTRLVOLUME)) return DSERR_CONTROLUNAVAIL;
    return lom_voice_set_volume_mdb(b->v, v) == LOM_OK ? DD_OK : E_INVALIDARG_;
}

static int32_t b_SetPan(dsb_t *b, int32_t p)
{
    if (!(b->flags & DSBCAPS_CTRLPAN)) return DSERR_CONTROLUNAVAIL;
    return lom_voice_set_pan(b->v, p) == LOM_OK ? DD_OK : E_INVALIDARG_;
}

static int32_t b_SetFrequency(dsb_t *b, uint32_t f)
{
    if (!(b->flags & DSBCAPS_CTRLFREQUENCY)) return DSERR_CONTROLUNAVAIL;
    return lom_voice_set_frequency(b->v, f) == LOM_OK ? DD_OK : E_INVALIDARG_;
}

static int32_t b_Stop(dsb_t *b) { return lom_voice_stop(b->v) == LOM_OK ? DD_OK : E_FAIL_; }

static int32_t b_Unlock(dsb_t *b, void *p1, uint32_t n1, void *p2, uint32_t n2) { return lom_voice_unlock(b->v, p1, n1, p2, n2) == LOM_OK ? DD_OK : E_INVALIDARG_; }

static int32_t b_Restore(dsb_t *b)
{
    (void)b;
    return DD_OK;
}

const void *const com_dsb_vt[21] = {V(b_QueryInterface), V(b_AddRef), V(b_Release), V(b_GetCaps), V(b_GetCurrentPosition), V(b_GetFormat), V(b_GetVolume), V(b_GetPan),
    V(b_GetFrequency), V(b_GetStatus), V(b_Initialize), V(b_Lock), V(b_Play), V(b_SetCurrentPosition), V(b_SetFormat), V(b_SetVolume), V(b_SetPan),
    V(b_SetFrequency), V(b_Stop), V(b_Unlock), V(b_Restore)};

int32_t lom_native_DirectSoundCreate(const void *guid, void **out, void *outer)
{
    if (!out) return E_INVALIDARG_;
    *out = NULL;
    if ((uint32_t)(uintptr_t)outer) return CLASS_E_NOAGGREGATION_;
    if ((uint32_t)(uintptr_t)guid && !guid_is(guid, 0xdef00000, 0x9c6d, 0x47ed, k_dev4) && !guid_is(guid, 0xdef00002, 0x9c6d, 0x47ed, k_dev4)) return DSERR_NODRIVER;
    if (!audio_up()) return DSERR_NODRIVER;
    ds_t *d = lom_alloc(sizeof *d, true);
    if (!d) return E_OUTOFMEMORY_;
    d->vt = com_ds_vt;
    d->ref = 1;
    d->magic = MAGIC_DS;
    d->level = DSSCL_NORMAL;
    *out = d;
    return DD_OK;
}

void lom_bypass_log(const char *s)
{
    fprintf(stderr, "lom bypass: %s\n", s);
}

static volatile int wd_last_throw, wd_throws;
static volatile unsigned wd_tag;
static volatile int wd_lo, wd_idx, wd_dep;
static const char *volatile wd_name;

void lom_dictfull(int count, int top, int key, int cap)
{
    static int n;
    if (n < 20) { n++; lom_log(LOM_LOG_WARN, "dictfull count=%d top=%d key=%d cap=%d lastname=%s lastidx=%d", count, top, key, cap, wd_name ? wd_name : "-", wd_idx); }
}

#define COV_N 262144
static void *cov_set[COV_N];
static int cov_cnt;
static time_t cov_last;
static void cov_dump(void)
{
    const char *path = getenv("LOM_COV");
    if (!path) return;
    FILE *f = fopen(path, "w");
    if (!f) return;
    for (int i = 0; i < COV_N; i++) {
        if (!cov_set[i]) continue;
        Dl_info di;
        if (dladdr(cov_set[i], &di) && di.dli_sname) fprintf(f, "%s\n", di.dli_sname);
    }
    fclose(f);
}
__attribute__((no_instrument_function)) void __cyg_profile_func_enter(void *fn, void *cs)
{
    unsigned long h = ((unsigned long)fn >> 2) * 0x9E3779B97F4A7C15UL >> 46;
    for (;;) {
        h &= COV_N - 1;
        if (cov_set[h] == fn) return;
        if (!cov_set[h]) break;
        h++;
    }
    cov_set[h] = fn;
    cov_cnt++;
    time_t t = time(0);
    if (t != cov_last) { cov_last = t; cov_dump(); }
}
__attribute__((no_instrument_function)) void __cyg_profile_func_exit(void *fn, void *cs) {}
__attribute__((constructor)) static void cov_init(void) { atexit(cov_dump); }

long lom_unsolved(const char *site, int cls, long off)
{
    static const char *tab[16384];
    static int trap = -1;
    if (trap < 0) {
        const char *e = getenv("LOM_UNSOLVED_TRAP");
        trap = e && *e == '1';
    }
    unsigned h = (unsigned)(((unsigned long)site >> 3) * 2654435761u) & 16383;
    while (tab[h] && tab[h] != site)
        h = (h + 1) & 16383;
    if (!tab[h]) {
        tab[h] = site;
        lom_log(LOM_LOG_WARN, "unsolved %d %s off=%ld", cls, site, off);
    }
    if (trap)
        abort();
    return off;
}
extern void lom_cb_cs_thunk(void *, int *) __asm__("__Z19cs_run_thunk_4bb020PvPi");
extern void lom_cb_net_cb(void *, int **) __asm__("__Z13net_cb_437fa0P6G2BNetPPi");
static void *lom_cb_tab[256];
static int lom_cb_n;
static volatile int lom_cb_lock;
int lom_cb_reg(void *p)
{
    int i, h;
    while (__sync_lock_test_and_set(&lom_cb_lock, 1)) {}
    for (i = 0; i < lom_cb_n; i++)
        if (lom_cb_tab[i] == p) break;
    if (i == lom_cb_n) {
        if (i >= 256) abort();
        lom_cb_tab[i] = p;
        lom_cb_n = i + 1;
    }
    h = i + 1;
    __sync_lock_release(&lom_cb_lock);
    return h;
}
static unsigned long lom_svb_tab[4096];
static int lom_svb_n;
unsigned long lom_sv_box(unsigned tag, unsigned long v)
{
    int i;
    unsigned t = tag & 0xff;
    if (t < 6 || t > 9) return v;
    while (__sync_lock_test_and_set(&lom_cb_lock, 1)) {}
    for (i = 0; i < lom_svb_n; i++)
        if (lom_svb_tab[i] == v) break;
    if (i == lom_svb_n) {
        if (i >= 4096) abort();
        lom_svb_tab[i] = v;
        lom_svb_n = i + 1;
    }
    __sync_lock_release(&lom_cb_lock);
    return (unsigned long)i + 1;
}
unsigned long lom_sv_unbox(unsigned tag, unsigned h)
{
    unsigned t = tag & 0xff;
    if (t < 6 || t > 9) return h;
    if (h < 1 || h > (unsigned)lom_svb_n) {
        lom_log(LOM_LOG_WARN, "bad script value handle tag %x h %u", tag, h);
        abort();
    }
    return lom_svb_tab[h - 1];
}
void lom_job_cb(int kind, int h, int *q)
{
    void *o;
    if (h < 1 || h > lom_cb_n) {
        lom_log(LOM_LOG_WARN, "job callback bad handle kind %d h %d", kind, h);
        abort();
    }
    o = lom_cb_tab[h - 1];
    if (kind == 1) lom_cb_cs_thunk(o, q);
    else if (kind == 2) lom_cb_net_cb(o, (int **)q);
    else {
        lom_log(LOM_LOG_WARN, "job callback unknown kind %d h %d", kind, h);
        abort();
    }
}
void *lom_pl_field(void *t, int o)
{
    switch (o) {
    case 0x15a8: return (char *)t + 5872;
    case 0x15b0: return (char *)t + 5880;
    case 0x15b8: return (char *)t + 5888;
    case 0x15d8: return (char *)t + 5920;
    }
    abort();
}
char *lom_cs_arr(void *t) { char *r; memcpy(&r, (char *)t + 56, sizeof r); return r; }
int lom_cs_n(void *t) { int n; memcpy(&n, (char *)t + 64, sizeof n); return n; }
void lom_job_set(void *rec, int kind, int h) { char *c = (char *)rec; memcpy(c + 0xf0, &kind, 4); memcpy(c + 0xf4, &h, 4); }
void lom_job_run(const void *rec, int *q) { int k, h; memcpy(&k, (const char *)rec + 0xf0, 4); memcpy(&h, (const char *)rec + 0xf4, 4); lom_job_cb(k, h, q); }
void lom_dbg_tn(const char *tag, long a, long b, long c, long d)
{
    static const char *names[32];
    static unsigned cnt[32];
    static int on = -1;
    if (on < 0) on = getenv("LOM_TNPROBE") != NULL;
    if (!on) return;
    int k = 0;
    while (k < 31 && names[k] && strcmp(names[k], tag)) k++;
    if (!names[k]) names[k] = tag;
    unsigned n = ++cnt[k];
    if (n <= 24 || !(n & (n - 1)) || (tag[0] == 'Z' && n <= 6000)) lom_log(LOM_LOG_WARN, "tnprobe %s %ld %ld %ld %ld n%u", tag, a, b, c, d, n);
}

void lom_bad_tag(unsigned tag, long payload, int idx, int depth)
{
    static int n;
    if (n < 2) {
        void *fr[14];
        int k = backtrace(fr, 14);
        fflush(stdout);
        backtrace_symbols_fd(fr, k, 2);
    }
    if (n < 4000) { n++; lom_log(LOM_LOG_WARN, "badtag tag=%x payload=%lx idx=%d depth=%d lastname=%s lastidx=%d", tag, payload, idx, depth, wd_name ? wd_name : "-", wd_idx); }
}

void lom_script_trace(int code)
{
    static int n;
    static int off = -1;
    if (off < 0) { const char *e = getenv("LOM_SCRIPT_TRACE"); off = e && *e == '0'; }
    wd_last_throw = code;
    wd_throws++;
    if (off) return;
    if (n < 60) { n++; lom_log(LOM_LOG_WARN, "script-throw code=%d", code); }
    if (wd_throws <= 3) { void *fr[16]; int k = backtrace(fr, 16); fflush(stdout); backtrace_symbols_fd(fr, k, 2); }
}

void lom_for_trace(const void *a, const void *b, const void *c, const void *p)
{
    static int n;
    if (n < 120) {
        n++;
        lom_log(LOM_LOG_WARN, "script-for init=%x:%d inc=%x:%d lim=%x:%d body=%x", *(const unsigned *)a, *(const int *)((const char *)a + 8),
                *(const unsigned *)b, *(const int *)((const char *)b + 8), *(const unsigned *)c, *(const int *)((const char *)c + 8), *(const unsigned *)p);
    }
}

typedef struct { int a, b, c, cur; long iters; } wd_for_t;
static wd_for_t wd_fors[8];
static volatile int wd_fdepth, wd_depth, wd_started;
static volatile long wd_top_start, wd_beat, wd_limit = 10000;
static void *volatile wd_gs;
static volatile unsigned wd_tag;
static volatile int wd_lo, wd_idx, wd_dep;
static const char *volatile wd_name;


typedef struct { const char *nm; char kind; int depth; int na; unsigned t[3]; long v[3]; int rn; unsigned rt; long rv; int err; } vmt_ent;
static vmt_ent vmt_ring[200];
static unsigned long vmt_rn;
static int vmt_skip, vmt_nlog;
static int vmt_mask = -2, vmt_player = -1, vmt_dumped, vmt_started;
static long vmt_turn_ms, vmt_ops, vmt_starts;
static const void *vmt_army_ptr;
static int vmt_army_id, vmt_army_done[16];
static long vmt_now(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec * 1000L + ts.tv_nsec / 1000000L;
}
static int vmt_on_(void)
{
    if (vmt_mask == -2) { const char *e = getenv("LOM_VMTRACE"); vmt_mask = e ? atoi(e) : 0; }
    if (!vmt_mask || vmt_player < 0 || vmt_player > 15) return 0;
    return (vmt_mask >> vmt_player) & 1;
}
int lom_vmt_on(void) { return vmt_on_(); }
static void vmt_armydump(const char *why)
{
    if (!vmt_army_ptr) return;
    const int *w = (const int *)vmt_army_ptr;
    char line[400];
    int n = 0;
    lom_log(LOM_LOG_WARN, "vmt army %s p%d id=%d ptr=%p", why, vmt_player, vmt_army_id, vmt_army_ptr);
    line[0] = 0;
    for (int i = 0; i < 0x200; i++) {
        if (!w[i]) continue;
        n += snprintf(line + n, sizeof line - n, " %x=%x", i * 4, (unsigned)w[i]);
        if (n > 300) { lom_log(LOM_LOG_WARN, "vmt aw%s", line); n = 0; line[0] = 0; }
    }
    if (n) lom_log(LOM_LOG_WARN, "vmt aw%s", line);
}
static void vmt_dump(const char *why)
{
    unsigned long n = vmt_rn;
    unsigned long from = n > 200 ? n - 200 : 0;
    lom_log(LOM_LOG_WARN, "vmt DUMP %s p%d ops=%ld starts=%ld ring=%lu", why, vmt_player, vmt_ops, vmt_starts, n);
    for (unsigned long i = from; i < n; i++) {
        vmt_ent *e = &vmt_ring[i % 200];
        lom_log(LOM_LOG_WARN, "vmt r%lu %c d%d %s a=%d[%x:%ld %x:%ld %x:%ld] -> n%d %x:%ld err%d", i, e->kind, e->depth, e->nm, e->na, e->t[0], e->v[0], e->t[1], e->v[1], e->t[2], e->v[2], e->rn, e->rt, e->rv, e->err);
    }
    vmt_armydump("at-dump");
}
static void *vmt_thread(void *arg)
{
    (void)arg;
    for (;;) {
        usleep(500000);
        if (vmt_on_() && !vmt_dumped && vmt_now() - vmt_turn_ms > 20000) {
            vmt_dumped = 1;
            vmt_dump("no-progress-20s");
        }
    }
    return 0;
}
void lom_vmt_player(int p)
{
    if (vmt_mask == -2) vmt_on_();
    if (!vmt_mask || p == vmt_player) return;
    vmt_player = p;
    vmt_turn_ms = vmt_now();
    vmt_dumped = 0;
    vmt_ops = 0;
    vmt_starts = 0;
    vmt_nlog = 0;
    vmt_army_ptr = 0;
    if (!vmt_started) { vmt_started = 1; pthread_t t; pthread_create(&t, 0, vmt_thread, 0); pthread_detach(t); }
    lom_log(LOM_LOG_WARN, "vmt turn-start p%d active=%d", p, vmt_on_());
}
void lom_vmt_pre(void *op, const void *top, int avail, int depth)
{
    if (!vmt_on_() || vmt_skip) return;
    Dl_info di;
    vmt_ent *e = &vmt_ring[vmt_rn++ % 200];
    memset(e, 0, sizeof *e);
    e->nm = (dladdr(op, &di) && di.dli_sname) ? di.dli_sname : "?";
    e->kind = 'O';
    e->depth = depth;
    e->na = avail;
    for (int i = 0; i < 3 && i < avail; i++) { e->t[i] = *(const unsigned *)((const char *)top + 16 * i); e->v[i] = *(const long *)((const char *)top + 16 * i + 8); }
    vmt_ops++;
}
void lom_vmt_post(const void *top, int avail)
{
    if (!vmt_on_() || vmt_skip) return;
    vmt_ent *e = &vmt_ring[(vmt_rn - 1) % 200];
    e->rn = avail;
    if (avail > 0) { e->rt = *(const unsigned *)top; e->rv = *(const long *)((const char *)top + 8); }
}
void lom_vmt_name(const char *name, int depth, int idx)
{
    if (!vmt_on_() || vmt_skip) return;
    vmt_ent *e = &vmt_ring[vmt_rn++ % 200];
    memset(e, 0, sizeof *e);
    e->nm = name ? name : "-";
    e->kind = 'N';
    e->depth = depth;
    e->na = idx;
}

const char *lom_script_error_text;
void lom_vmt_err(int code, const char *text)
{
    lom_script_error_text = text;
    if (!vmt_on_()) return;
    vmt_ent *e = &vmt_ring[vmt_rn++ % 200];
    memset(e, 0, sizeof *e);
    e->nm = "THROW";
    e->kind = 'E';
    e->err = code;
    lom_log(LOM_LOG_WARN, "vmt THROW p%d code=%d text=%s ops=%ld", vmt_player, code, text ? text : "-", vmt_ops);
}
void lom_vmt_army(const void *rec, int id, int step, int steps)
{
    if (!vmt_on_()) return;
    if (vmt_player < 0 || vmt_player > 15) return;
    vmt_army_ptr = rec;
    vmt_army_id = id;
    if (!vmt_army_done[vmt_player]) {
        vmt_army_done[vmt_player] = 1;
        vmt_armydump("first-step");
    }
    (void)step; (void)steps;
}
static void vmt_top(int enter)
{
    if (!vmt_on_()) return;
    if (enter) {
        void *fr[10];
        int k = backtrace(fr, 10);
        char buf[600];
        int n = 0;
        buf[0] = 0;
        vmt_skip = 0;
        for (int i = 2; i < k && i < 9; i++) {
            Dl_info di;
            const char *nm = (dladdr(fr[i], &di) && di.dli_sname) ? di.dli_sname : "?";
            if (strstr(nm, "bar_draw") || strstr(nm, "draw")) vmt_skip = 1;
            n += snprintf(buf + n, sizeof buf - n, " < %s", nm);
        }
        if (vmt_skip) return;
        vmt_starts++;
        if (vmt_nlog++ < 400) lom_log(LOM_LOG_WARN, "vmt START p%d #%ld%s", vmt_player, vmt_starts, buf);
    } else if (!vmt_skip) {
        if (vmt_nlog < 400) lom_log(LOM_LOG_WARN, "vmt END p%d ops=%ld", vmt_player, vmt_ops);
    }
}
void lom_wd_item(unsigned tag, int lo, int idx, int depth, const char *name)
{
    if (vmt_mask != 0 && vmt_on_()) lom_vmt_name(name, depth, idx);
    wd_tag = tag; wd_lo = lo; wd_idx = idx; wd_dep = depth; wd_name = name;
}

static long wd_now(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec * 1000L + ts.tv_nsec / 1000000L;
}

void lom_wd_beat(void) { wd_beat = wd_now(); }

static void *wd_thread(void *arg)
{
    long last = 0;
    (void)arg;
    for (;;) {
        usleep(250000);
        long now = wd_now();
        int top = wd_depth > 0 && now - wd_top_start > wd_limit;
        int pump = wd_beat != 0 && now - wd_beat > wd_limit;
        if (!(top || pump) || now - last < 2000) continue;
        last = now;
        char buf[600];
        buf[0] = 0;
        if (wd_depth > 0) snprintf(buf, sizeof buf, "op=%x:%d name=%s item=%d procdepth=%d", wd_tag, wd_lo, wd_name ? wd_name : "-", wd_idx, wd_dep);
        int fd = wd_fdepth;
        if (fd > 8) fd = 8;
        char fb[200];
        fb[0] = 0;
        if (fd > 0) {
            wd_for_t *f = &wd_fors[fd - 1];
            snprintf(fb, sizeof fb, "for depth=%d init=%d inc=%d lim=%d cur=%d iters=%ld", fd, f->a, f->b, f->c, f->cur, f->iters);
        }
        lom_log(LOM_LOG_WARN, "WATCHDOG top=%d(%ldms) pump=%d(%ldms) throws=%d last=%d | %s | %s", top, wd_depth > 0 ? now - wd_top_start : 0L, pump, wd_beat ? now - wd_beat : 0L, wd_throws, wd_last_throw, fb, buf);
    }
    return 0;
}

void lom_wd_top(void *gs, int enter)
{
    if (!wd_started) {
        wd_started = 1;
        wd_beat = wd_now();
        if (getenv("LOM_WD_MS") && atol(getenv("LOM_WD_MS")) > 0) wd_limit = atol(getenv("LOM_WD_MS"));
        if (!getenv("LOM_WATCHDOG_OFF")) {
            pthread_t t;
            pthread_create(&t, 0, wd_thread, 0);
            pthread_detach(t);
        }
    }
    if (enter) {
        if (wd_depth++ == 0) { wd_top_start = wd_now(); wd_gs = gs; vmt_top(1); }
    } else if (wd_depth > 0) {
        wd_depth--;
        if (wd_depth == 0) vmt_top(0);
    }
}

static int wd_iv(const void *p) { return *(const int *)((const char *)p + 8); }

void lom_wd_for(int op, const void *pa, const void *pb, const void *pc)
{
    int a = 0, b = 0, c = 0;
    if (op == 0) { a = wd_iv(pa); b = wd_iv(pb); c = wd_iv(pc); } else if (op == 2) a = wd_iv(pa);
    if (op == 0) {
        int d = wd_fdepth;
        if (d < 8) { wd_fors[d].a = a; wd_fors[d].b = b; wd_fors[d].c = c; wd_fors[d].cur = a; wd_fors[d].iters = 0; }
        wd_fdepth = d + 1;
    } else if (op == 1) {
        if (wd_fdepth > 0) wd_fdepth--;
    } else {
        int d = wd_fdepth - 1;
        if (d >= 0 && d < 8) { wd_fors[d].cur = a; wd_fors[d].iters++; }
    }
}

const int lom_tn_off[5] = { 3440, 152, 328, 8008, 3392 };

#define LOM_G11_SUB_OFF 296
extern void lom_cs_delete_sym(void *) __asm__("__ZN4G8Cs7f4baa40Ev");
void lom_g11_sub_dtor(void *g)
{
    lom_cs_delete_sym((char *)g + LOM_G11_SUB_OFF);
}
