#include "lom_platform.h"
#include <string.h>
#include "smacker.h"

#define HDR_BYTES (LOM_SMK_HEADER_WORDS * 4)

struct lom_smk {
    smk s;
    uint8_t *own;
    const uint8_t *data;
    size_t size;
    lom_smk_info info;
    const uint8_t *ftype;
    uint32_t nchunks;
    uint32_t ring;
    uint32_t fn;
    uint32_t adv;
    int pal_new;
    uint8_t pal0[768];
    uint8_t pal[768];
    uint32_t t0;
};

static uint32_t rd32(const uint8_t *p) { return (uint32_t)p[0] | (uint32_t)p[1] << 8 | (uint32_t)p[2] << 16 | (uint32_t)p[3] << 24; }

static int open_status(int *st, int v)
{
    if (st) *st = v;
    return v;
}

lom_smk *lom_smk_open_memory(const uint8_t *data, size_t size, int *status)
{
    open_status(status, LOM_E_FAIL);
    if (!data || size < HDR_BYTES + 4 || rd32(data) != 0x324b4d53u) return NULL;
    lom_smk *o = lom_alloc(sizeof *o, true);
    if (!o) return NULL;
    o->data = data;
    o->size = size;
    uint32_t f = rd32(data + 12), ring = rd32(data + 20) & 1u;
    if (f == 0 || f > 0x100000u || (size_t)HDR_BYTES + (size_t)(f + ring) * 5 > size) {
        lom_free(o);
        return NULL;
    }
    o->nchunks = f + ring;
    o->ring = ring;
    o->ftype = data + HDR_BYTES + (size_t)o->nchunks * 4;
    o->s = smk_open_memory(data, (unsigned long)size);
    if (!o->s) {
        lom_free(o);
        return NULL;
    }
    unsigned long fr, fc, w, h;
    double usf;
    unsigned char ys, tm, ch[7], bd[7];
    unsigned long ar[7];
    if (smk_info_all(o->s, &fr, &fc, &usf) < 0 || smk_info_video(o->s, &w, &h, &ys) < 0 || smk_info_audio(o->s, &tm, ch, bd, ar) < 0) {
        smk_close(o->s);
        lom_free(o);
        return NULL;
    }
    smk_enable_video(o->s, 1);
    for (unsigned t = 0; t < LOM_SMK_TRACKS; t++)
        if (tm & (1u << t)) smk_enable_audio(o->s, (unsigned char)t, 1);
    lom_smk_info *i = &o->info;
    i->width = (uint32_t)w;
    i->height = (uint32_t)h;
    i->frame_count = (uint32_t)fc;
    i->usec_per_frame = usf >= UINT32_MAX ? UINT32_MAX : usf > 0 ? (uint32_t)usf : 0;
    for (unsigned k = 0; k < LOM_SMK_HEADER_WORDS; k++) i->header[k] = rd32(data + k * 4);
    i->audio_tracks = tm;
    for (unsigned t = 0; t < LOM_SMK_TRACKS; t++) {
        i->channels[t] = ch[t];
        i->bitdepth[t] = bd[t];
        i->rate[t] = (uint32_t)ar[t];
    }
    if (smk_first(o->s) < 0) {
        smk_close(o->s);
        lom_free(o);
        return NULL;
    }
    o->pal_new = o->ftype[0] & 1;
    memcpy(o->pal0, smk_get_palette(o->s), 768);
    memcpy(o->pal, o->pal0, 768);
    open_status(status, LOM_OK);
    return o;
}

lom_smk *lom_smk_open(const char *path, int *status)
{
    int st = LOM_E_FAIL;
    lom_file *f = lom_file_open_ex(path, LOM_OPEN_READ, LOM_OPEN_EXISTING, &st);
    if (!f) {
        open_status(status, st);
        return NULL;
    }
    size_t n = 0;
    uint8_t *buf = lom_file_map_copy(f, &n);
    lom_file_close(f);
    if (!buf) {
#ifdef _WIN32
        lom_log(LOM_LOG_WARN, "movie could not be read: %s (%zu bytes)", path, n);
#endif
        open_status(status, LOM_E_IO);
        return NULL;
    }
    lom_smk *o = lom_smk_open_memory(buf, n, status);
    if (!o) {
        lom_free(buf);
        return NULL;
    }
    o->own = buf;
    return o;
}

void lom_smk_close(lom_smk *s)
{
    if (!s) return;
    smk_close(s->s);
    lom_free(s->own);
    lom_free(s);
}

const lom_smk_info *lom_smk_get_info(const lom_smk *s) { return &s->info; }
uint32_t lom_smk_frame(const lom_smk *s) { return s->fn; }
uint32_t lom_smk_advance_count(const lom_smk *s) { return s->adv; }

int lom_smk_next(lom_smk *s)
{
    uint32_t f = s->info.frame_count, nf = s->fn + 1;
    int wrapped = nf >= f, rc;
    uint8_t prev[768];
    memcpy(prev, s->pal, 768);
    s->pal_new = 0;
    if (!wrapped || s->ring) {
        rc = smk_next(s->s);
        if (rc == SMK_DONE) rc = smk_first(s->s);
    } else {
        rc = smk_first(s->s);
    }
    s->fn = wrapped ? 0 : nf;
    s->adv++;
    if (rc < 0) return LOM_E_FAIL;
    uint32_t chunk = wrapped && !s->ring ? 0 : (wrapped ? f : nf);
    if (chunk < s->nchunks) s->pal_new = s->ftype[chunk] & 1;
    if (s->pal_new) memcpy(s->pal, smk_get_palette(s->s), 768);
    if (wrapped) {
        memcpy(s->pal, s->pal0, 768);
        s->pal_new = memcmp(prev, s->pal0, 768) != 0;
    }
    return wrapped ? 1 : 0;
}

const uint8_t *lom_smk_pixels(const lom_smk *s) { return smk_get_video(s->s); }
const uint8_t *lom_smk_palette(const lom_smk *s) { return s->pal; }
int lom_smk_palette_changed(const lom_smk *s) { return s->pal_new; }

const uint8_t *lom_smk_audio(const lom_smk *s, unsigned track, uint32_t *bytes)
{
    if (bytes) *bytes = 0;
    if (track >= LOM_SMK_TRACKS || !(s->info.audio_tracks & (1u << track))) return NULL;
    if (bytes) *bytes = (uint32_t)smk_get_audio_size(s->s, (unsigned char)track);
    return smk_get_audio(s->s, (unsigned char)track);
}

int lom_smk_blit(const lom_smk *s, uint8_t *dst, uint32_t pitch, uint32_t left, uint32_t top, uint32_t dst_height)
{
    const uint8_t *src = smk_get_video(s->s);
    uint32_t w = s->info.width, h = s->info.height;
    if (!src || !dst || pitch < left + w) return LOM_E_ARG;
    if (top >= dst_height) return LOM_OK;
    if (h > dst_height - top) h = dst_height - top;
    for (uint32_t y = 0; y < h; y++) memcpy(dst + (size_t)(top + y) * pitch + left, src + (size_t)y * w, w);
    return LOM_OK;
}

void lom_smk_clock_start(lom_smk *s, uint32_t now_ms) { s->t0 = now_ms; }

int lom_smk_wait(const lom_smk *s, uint32_t now_ms)
{
    uint64_t elapsed_us = (uint64_t)(uint32_t)(now_ms - s->t0) * 1000u;
    uint64_t due_us = (uint64_t)s->adv * (uint64_t)s->info.usec_per_frame;
    return elapsed_us < due_us;
}

void lom_aring_init(lom_aring *r, uint32_t size, uint32_t step, uint32_t ring_ms)
{
    memset(r, 0, sizeof *r);
    r->size = size;
    r->step = step ? step : 1;
    r->ring_ms = ring_ms;
}

int64_t lom_aring_lead(const lom_aring *r) { return (int64_t)(r->wrote - r->played); }

uint32_t lom_aring_plan(lom_aring *r, uint32_t play, uint32_t write_cur, uint32_t n, uint32_t now_ms, lom_aring_span *out)
{
    memset(out, 0, sizeof *out);
    if (r->started) {
        if ((uint32_t)(now_ms - r->last_ms) >= r->ring_ms) r->played = r->wrote;
        else r->played += (play + r->size - r->last_play) % r->size;
        r->last_ms = now_ms;
        r->last_play = play;
        if (r->played >= r->wrote) {
            uint32_t margin = (write_cur + r->size - play) % r->size;
            r->wpos = write_cur;
            r->wrote = r->played + margin;
        }
    }
    uint64_t space = r->size - (r->wrote - r->played);
    if (n > space) n = (uint32_t)space;
    n -= n % r->step;
    if (!n) return 0;
    out->off = r->wpos;
    out->n = n;
    out->start = !r->started;
    if (!r->started) {
        r->started = 1;
        r->last_play = play;
        r->last_ms = now_ms;
    }
    r->wpos = (r->wpos + n) % r->size;
    r->wrote += n;
    return n;
}
