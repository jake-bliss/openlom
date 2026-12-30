#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "lom_platform.h"
#include "lom_headless.h"
#include "lom_native.h"
#include "com_internal.h"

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

typedef struct { uint32_t size, flags, bytes, reserved; const void *fmt; } ds_desc;
typedef struct __attribute__((packed)) { uint16_t tag, ch; uint32_t sr, avg; uint16_t align, bits, cb; } ds_wfx;
typedef struct { uint32_t size, flags, bytes, unlock_rate, cpu; } ds_caps;

_Static_assert(sizeof(ds_wfx) == 18 && sizeof(ds_caps) == 20, "small structs");
_Static_assert(offsetof(ds_desc, fmt) == 0x10 && sizeof(ds_desc) == DSBD_V1_64, "ds_desc");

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
    if (lom_headless() && !getenv("SDL_AUDIO_DRIVER")) setenv("SDL_AUDIO_DRIVER", "dummy", 0);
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
