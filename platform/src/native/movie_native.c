#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include "lom_platform.h"

#define MOVIE_HEADER 0x400u
#define OFF_NEWPAL 0x68u
#define OFF_PAL 0x6cu
#define OFF_FRAMENUM 0x374u
#define MOVIE_TRACK1 0x2000u
#define OUT_RATE 44100u
#define OUT_CHANNELS 2u
#define SLACK_SECONDS 2u
#define STALL_MS 500u

struct movie {
    uint8_t pub[MOVIE_HEADER];
    lom_smk *s;
    uint8_t *dst;
    uint32_t pitch, left, top, dh;
    int clocked;
    lom_voice *v;
    int sound;
    uint32_t block, rate, cap, at, pushed, last_pos, stall_pos, stall_ms;
    uint64_t fed;
};

static void movie_sync(struct movie *m)
{
    uint32_t newpal = (uint32_t)lom_smk_palette_changed(m->s);
    uint32_t frame = lom_smk_frame(m->s);
    memcpy(m->pub + OFF_NEWPAL, &newpal, sizeof newpal);
    memcpy(m->pub + OFF_PAL, lom_smk_palette(m->s), 768);
    memcpy(m->pub + OFF_FRAMENUM, &frame, sizeof frame);
}

static int skipped_under_drive(const char *name)
{
    const char *base = name;
    for (const char *p = name; *p; p++)
        if (*p == '/' || *p == '\\') base = p + 1;
    if (strcasecmp(base, "intro.smk") && strcasecmp(base, "imptitle.smk") && strcasecmp(base, "credits.smk")) return 0;
    if (getenv("LOM_NET_REJOIN")) return 1;
    if (getenv("LOM_DRIVE_BOOTVIDEO")) return 0;
    return getenv("LOM_DRIVE") || getenv("LOM_DRIVE_FIFO");
}

static void sound_drop(struct movie *m)
{
    lom_voice_release(m->v);
    m->v = NULL;
}

static void sound_init(struct movie *m, unsigned flags)
{
    const lom_smk_info *i = lom_smk_get_info(m->s);
    m->pushed = UINT32_MAX;
    if (!(flags & MOVIE_TRACK1) || !(i->audio_tracks & 1u) || lom_tape_mode() != LOM_TAPE_OFF) return;
    m->block = (uint32_t)i->channels[0] * i->bitdepth[0] / 8u;
    m->rate = i->rate[0];
    uint64_t frames = (uint64_t)i->frame_count * i->usec_per_frame * m->rate / 1000000u;
    uint64_t cap = (frames + SLACK_SECONDS * m->rate) * m->block;
    if (!m->block || cap > 0x4000000u) return;
    m->cap = (uint32_t)cap;
    m->sound = 1;
}

static int headless(void)
{
    const char *h = getenv("LOM_T3_HEADLESS"), *v = getenv("SDL_VIDEODRIVER");
    if (!v) v = getenv("SDL_VIDEO_DRIVER");
    return (h && h[0] && h[0] != '0') || (v && !strcasecmp(v, "dummy"));
}

static int sound_voice(struct movie *m)
{
    const lom_smk_info *i = lom_smk_get_info(m->s);
    lom_audio_fmt f = {m->rate, i->channels[0], i->bitdepth[0]};
    if (headless()) setenv("SDL_AUDIO_DRIVER", "dummy", 0);
    if (lom_audio_open(OUT_RATE, OUT_CHANNELS) != LOM_OK) return 0;
    m->v = lom_voice_create(&f, m->cap);
    if (!m->v) return 0;
    lom_voice_set_global_focus(m->v, true);
    m->at = 0;
    m->last_pos = 0;
    m->stall_pos = UINT32_MAX;
    lom_voice_play(m->v, 0);
    return 1;
}

static void sound_push(struct movie *m)
{
    uint32_t n = 0, pos = 0, wr = 0;
    uint32_t adv = lom_smk_advance_count(m->s);
    if (!m->sound || adv == m->pushed) return;
    m->pushed = adv;
    const uint8_t *data = lom_smk_audio(m->s, 0, &n);
    if (!data || !n) return;
    if (m->v) {
        lom_voice_position(m->v, &pos, &wr);
        if (pos < m->last_pos) sound_drop(m);
    }
    if (!m->v) {
        if (!sound_voice(m)) {
            m->sound = 0;
            return;
        }
    } else {
        m->last_pos = pos;
        if (wr < pos) wr = m->cap;
        if (pos > m->at && wr > m->at) m->at = wr;
    }
    if (n > m->cap - m->at) n = m->cap - m->at;
    n -= n % m->block;
    void *p1, *p2;
    uint32_t n1, n2;
    if (!n || lom_voice_lock(m->v, m->at, n, &p1, &n1, &p2, &n2) != LOM_OK) return;
    memcpy(p1, data, n1);
    lom_voice_unlock(m->v, p1, n1, p2, n2);
    m->at += n1;
    m->fed += n1;
}

static int sound_wait(struct movie *m, uint32_t now)
{
    uint32_t pos = 0, wr = 0;
    int tick = lom_smk_wait(m->s, now);
    if (!m->v) return tick;
    uint32_t usec = lom_smk_get_info(m->s)->usec_per_frame;
    uint64_t adv = lom_smk_advance_count(m->s);
    uint32_t due_ms = (uint32_t)(adv * usec / 1000u);
    uint64_t due = adv * usec * m->rate / 1000000u * m->block;
    if (due > m->fed) return tick;
    uint64_t lead = m->rate / 100u * m->block;
    if (due + lead > m->fed) due = m->fed > lead ? m->fed - lead : 0;
    lom_voice_position(m->v, &pos, &wr);
    if (pos != m->stall_pos) {
        m->stall_pos = pos;
        m->stall_ms = now;
    } else if (now - m->stall_ms >= STALL_MS) {
        sound_drop(m);
        m->sound = 0;
        lom_smk_clock_start(m->s, now - due_ms);
        return 0;
    }
    int64_t played = (int64_t)pos - ((int64_t)m->at - (int64_t)m->fed);
    if (played < (int64_t)due) return 1;
    lom_smk_clock_start(m->s, now - due_ms);
    return 0;
}

void *lom_movie_open(const char *name, unsigned flags, int extra)
{
    int st = 0;
    (void)extra;
    if (name && skipped_under_drive(name)) return NULL;
    lom_smk *s = name ? lom_smk_open(name, &st) : NULL;
    struct movie *m = s ? (struct movie *)calloc(1, sizeof *m) : NULL;
    if (!m) {
        lom_smk_close(s);
        lom_log(LOM_LOG_WARN, "movie did not open: %s (status %d)", name ? name : "(null)", st);
        return NULL;
    }
    m->s = s;
    const lom_smk_info *i = lom_smk_get_info(s);
    memcpy(m->pub, i->header, sizeof i->header);
    movie_sync(m);
    sound_init(m, flags);
    lom_smk_clock_start(s, lom_ticks_site(LOM_TICK_SMK_START));
#ifdef _WIN32
    lom_log(LOM_LOG_INFO, "movie opened: %s", name);
#endif
    return m;
}

int lom_movie_close(struct movie *m)
{
    if (m) {
        sound_drop(m);
        lom_smk_close(m->s);
        free(m);
    }
    return 0;
}

int lom_movie_to_buffer(struct movie *m, unsigned left, unsigned top, unsigned pitch, unsigned dh, void *buf, unsigned flags)
{
    (void)flags;
    if (m) {
        m->dst = (uint8_t *)buf;
        m->pitch = pitch;
        m->left = left;
        m->top = top;
        m->dh = dh;
    }
    return 0;
}

int lom_movie_do_frame(struct movie *m)
{
    if (!m) return 0;
    if (!m->clocked) {
        m->clocked = 1;
        lom_smk_clock_start(m->s, lom_ticks_site(LOM_TICK_SMK_RESTART));
    }
    sound_push(m);
    if (m->dst) lom_smk_blit(m->s, m->dst, m->pitch, m->left, m->top, m->dh);
    return 0;
}

int lom_movie_next_frame(struct movie *m)
{
    if (m) {
        lom_smk_next(m->s);
        movie_sync(m);
    }
    return 0;
}

int lom_movie_wait(struct movie *m)
{
    return m ? sound_wait(m, lom_ticks_site(LOM_TICK_SMK_WAIT)) : 0;
}

int lom_movie_sound_on(struct movie *m, int on)
{
    if (!m) return 0;
    if (!on) {
        sound_drop(m);
        m->sound = 0;
    }
    return 0;
}

int lom_movie_use_sound_device(void *ds)
{
    (void)ds;
    return 0;
}
