#include "lom_platform.h"
#include "lom_internal.h"
#include <SDL3/SDL.h>
#include <math.h>
#include <string.h>
#ifdef LOM_TEST_HOOKS
#include <stdio.h>
#include <stdlib.h>
static FILE *g_dump, *g_trace, *g_ring;
static bool g_hold;
static void dump_init(void)
{
    const char *d = getenv("LOM_AUDIO_DUMP");
    if (!d || !*d || g_dump) return;
    g_dump = fopen(d, "wb");
    char t[600];
    snprintf(t, sizeof t, "%s.trace", d);
    g_trace = fopen(t, "w");
    snprintf(t, sizeof t, "%s.ring", d);
    g_ring = fopen(t, "wb");
}
static void dump_pcm(const void *p, size_t bytes)
{
    if (g_dump) fwrite(p, 1, bytes, g_dump);
}
#define TRACE(...) do { if (g_trace) { fprintf(g_trace, "%llu %llu ", (unsigned long long)A.mixed, (unsigned long long)SDL_GetTicksNS() / 1000u); fprintf(g_trace, __VA_ARGS__); fputc('\n', g_trace); fflush(g_trace); } } while (0)
#else
static void dump_init(void) {}
static void dump_pcm(const void *p, size_t bytes) { (void)p; (void)bytes; }
#define TRACE(...) ((void)0)
static const bool g_hold = false;
#endif

#define CHUNK_FRAMES 2048u
#define RING_FRAMES 16384u
#define PRIME_FRAMES 2048u
#define TRIM_SLACK 2048u
#define FADE_FRAMES 128u
#define TRIM_STEP 256u
#define WRITE_LEAD_DIV 100u
#define SINC_TAPS 32
#define SINC_LEAD 15
#define SINC_PHASES 256
#define SINC_BETA 7.0

typedef struct {
    uint8_t *data;
    uint32_t bytes;
    SDL_AtomicInt refs;
} pcm;

struct lom_voice {
    pcm *p;
    lom_audio_fmt fmt;
    uint32_t id, block, frames, freq;
    uint64_t pos;
    bool playing, looping, wrapped, global_focus;
    int vol, pan;
    float gl, gr;
    lom_voice *next, *prev;
};

static struct {
    SDL_Mutex *m;
    lom_voice *head;
    uint32_t rate;
    uint16_t ch;
    bool open, virt, wall, unfocused;
    SDL_AudioStream *st;
    uint32_t (*clock)(void);
    uint32_t last_ms;
    uint64_t rem, mixed;
    uint32_t nvoices, next_id;
    SDL_AtomicInt pcm_live;
    float acc[CHUNK_FRAMES * 2];
    int16_t pcm16[CHUNK_FRAMES * 2];
    int16_t ring[RING_FRAMES * 2];
    uint32_t rhead, rcount, fadein;
    int16_t lastout[2];
    lom_audio_feed_stats fs;
    uint64_t open_ns, last_cb_ns, report_ns;
    bool held;
} A;

static float sinc_tab[SINC_PHASES + 1][SINC_TAPS];
static SDL_InitState sinc_init;

static double bessel_i0(double x)
{
    double sum = 1.0, term = 1.0, q = x * x / 4.0;
    for (int k = 1; k < 64; k++) {
        term *= q / ((double)k * k);
        sum += term;
    }
    return sum;
}

static void sinc_build(void)
{
    if (!SDL_ShouldInit(&sinc_init)) return;
    const double half = SINC_TAPS / 2.0, norm = bessel_i0(SINC_BETA), pi = 3.14159265358979323846;
    for (int ph = 0; ph <= SINC_PHASES; ph++) {
        double f = (double)ph / SINC_PHASES, row[SINC_TAPS], sum = 0.0;
        for (int k = 0; k < SINC_TAPS; k++) {
            double x = (double)k - SINC_LEAD - f, r = x / half, h = 0.0;
            if (r > -1.0 && r < 1.0) {
                double sc = fabs(x) < 1e-12 ? 1.0 : sin(pi * x) / (pi * x);
                h = sc * bessel_i0(SINC_BETA * sqrt(1.0 - r * r)) / norm;
            }
            row[k] = h;
            sum += h;
        }
        for (int k = 0; k < SINC_TAPS; k++) sinc_tab[ph][k] = (float)(row[k] / sum);
    }
    SDL_SetInitialized(&sinc_init, true);
}

static float gain_of(int mdb)
{
    if (mdb <= -10000) return 0.0f;
    return powf(10.0f, (float)mdb / 2000.0f);
}

static void recalc(lom_voice *v)
{
    float l = gain_of(v->vol), r = l;
    if (v->pan > 0) l *= gain_of(-v->pan);
    else if (v->pan < 0) r *= gain_of(v->pan);
    v->gl = l;
    v->gr = r;
}

static void fetch(const lom_voice *v, uint32_t i, float *l, float *r)
{
    const uint8_t *d = v->p->data;
    if (v->fmt.bits == 16) {
        const int16_t *s = (const int16_t *)d;
        if (v->fmt.channels == 2) {
            *l = (float)s[2 * i] / 32768.0f;
            *r = (float)s[2 * i + 1] / 32768.0f;
        } else {
            *l = *r = (float)s[i] / 32768.0f;
        }
    } else if (v->fmt.channels == 2) {
        *l = ((float)d[2 * i] - 128.0f) / 128.0f;
        *r = ((float)d[2 * i + 1] - 128.0f) / 128.0f;
    } else {
        *l = *r = ((float)d[i] - 128.0f) / 128.0f;
    }
}

static uint64_t step_of(const lom_voice *v) { return ((uint64_t)v->freq << 32) / A.rate; }

static void advance(lom_voice *v, uint32_t frames)
{
    uint64_t end = (uint64_t)v->frames << 32, step = step_of(v), total = v->pos + (uint64_t)frames * step;
    if (v->looping) {
        if (total >= end) v->wrapped = true;
        v->pos = total % end;
    } else if (total >= end) {
        v->playing = false;
        v->pos = 0;
        v->wrapped = false;
    } else {
        v->pos = total;
    }
}

static void sinc_sample(const lom_voice *v, uint32_t i, uint32_t frac, float *l, float *r)
{
    uint32_t ph = frac >> 24;
    float pf = (float)(frac & 0xffffffu) / 16777216.0f, sl = 0.0f, sr = 0.0f;
    const float *a = sinc_tab[ph], *b = sinc_tab[ph + 1];
    if (i >= SINC_LEAD && i + SINC_TAPS - SINC_LEAD <= v->frames) {
        float h[SINC_TAPS];
        for (uint32_t k = 0; k < SINC_TAPS; k++) h[k] = a[k] + (b[k] - a[k]) * pf;
        const uint8_t *d = v->p->data;
        i -= SINC_LEAD;
        if (v->fmt.bits == 16) {
            const int16_t *s = (const int16_t *)d;
            if (v->fmt.channels == 2) {
                s += 2 * (size_t)i;
                for (uint32_t k = 0; k < SINC_TAPS; k++) { sl += (float)s[2 * k] * h[k]; sr += (float)s[2 * k + 1] * h[k]; }
                *l = sl / 32768.0f;
                *r = sr / 32768.0f;
            } else {
                s += i;
                for (uint32_t k = 0; k < SINC_TAPS; k++) sl += (float)s[k] * h[k];
                *l = *r = sl / 32768.0f;
            }
        } else if (v->fmt.channels == 2) {
            d += 2 * (size_t)i;
            float hs = 0.0f;
            for (uint32_t k = 0; k < SINC_TAPS; k++) { sl += (float)d[2 * k] * h[k]; sr += (float)d[2 * k + 1] * h[k]; hs += h[k]; }
            *l = (sl - 128.0f * hs) / 128.0f;
            *r = (sr - 128.0f * hs) / 128.0f;
        } else {
            d += i;
            float hs = 0.0f;
            for (uint32_t k = 0; k < SINC_TAPS; k++) { sl += (float)d[k] * h[k]; hs += h[k]; }
            *l = *r = (sl - 128.0f * hs) / 128.0f;
        }
        return;
    }
    for (uint32_t k = 0; k < SINC_TAPS; k++) {
        int64_t idx = (int64_t)i + k - SINC_LEAD;
        float tl, tr;
        if (idx < 0) {
            if (!v->looping || !v->wrapped) continue;
            idx = ((idx % (int64_t)v->frames) + (int64_t)v->frames) % (int64_t)v->frames;
        } else if (idx >= (int64_t)v->frames) {
            if (!v->looping) break;
            idx %= v->frames;
        }
        fetch(v, (uint32_t)idx, &tl, &tr);
        float h = a[k] + (b[k] - a[k]) * pf;
        sl += tl * h;
        sr += tr * h;
    }
    *l = sl;
    *r = sr;
}

static void render(lom_voice *v, uint32_t frames, float *acc)
{
    uint64_t end = (uint64_t)v->frames << 32, step = step_of(v);
    bool up = step < (1ull << 32);
    if (up) sinc_build();
    for (uint32_t n = 0; n < frames && v->playing; n++) {
        uint32_t i = (uint32_t)(v->pos >> 32), j = i + 1;
        float f = (float)(uint32_t)v->pos / 4294967296.0f, l0, r0, l1, r1;
        if (up) {
            sinc_sample(v, i, (uint32_t)v->pos, &l0, &r0);
            acc[2 * n] += l0 * v->gl;
            acc[2 * n + 1] += r0 * v->gr;
        } else {
            if (j >= v->frames) j = v->looping ? 0 : i;
            fetch(v, i, &l0, &r0);
            fetch(v, j, &l1, &r1);
            acc[2 * n] += (l0 + (l1 - l0) * f) * v->gl;
            acc[2 * n + 1] += (r0 + (r1 - r0) * f) * v->gr;
        }
        v->pos += step;
        if (v->pos >= end) {
            if (v->looping) {
                v->pos %= end;
                v->wrapped = true;
            } else {
                v->playing = false;
                v->pos = 0;
                v->wrapped = false;
            }
        }
    }
}

static void mix_locked(uint32_t frames, float *acc)
{
    if (acc) memset(acc, 0, (size_t)frames * 2 * sizeof(float));
    for (lom_voice *v = A.head; v; v = v->next) {
        if (!v->playing) continue;
        if (acc && (!A.unfocused || v->global_focus)) render(v, frames, acc);
        else advance(v, frames);
    }
    A.mixed += frames;
}

static void to_s16(const float *acc, uint32_t frames, int16_t *out)
{
    for (uint32_t n = 0; n < frames; n++) {
        float l = acc[2 * n], r = acc[2 * n + 1];
        if (A.ch == 1) {
            l = (l + r) * 0.5f;
            r = l;
        }
        if (l > 1.0f) l = 1.0f;
        if (l < -1.0f) l = -1.0f;
        if (r > 1.0f) r = 1.0f;
        if (r < -1.0f) r = -1.0f;
        out[(size_t)n * A.ch] = (int16_t)lrintf(l * 32767.0f);
        if (A.ch == 2) out[(size_t)n * 2 + 1] = (int16_t)lrintf(r * 32767.0f);
    }
}

static uint32_t default_clock(void) { return lom_ticks_peek(); }

static void prefer_wine_driver(void)
{
#ifdef _WIN32
    SDL_SharedObject *nt = SDL_LoadObject("ntdll.dll");
    if (!nt) return;
    if (SDL_LoadFunction(nt, "wine_get_version")) SDL_SetHintWithPriority(SDL_HINT_AUDIO_DRIVER, "directsound,wasapi", SDL_HINT_DEFAULT);
    SDL_UnloadObject(nt);
#endif
}

static void ring_push(const int16_t *src, uint32_t n)
{
    if (n > RING_FRAMES) {
        if (src) src += (size_t)(n - RING_FRAMES) * A.ch;
        n = RING_FRAMES;
    }
    if (A.rcount + n > RING_FRAMES) {
        uint32_t drop = A.rcount + n - RING_FRAMES;
        A.rhead = (A.rhead + drop) % RING_FRAMES;
        A.rcount -= drop;
    }
    uint32_t tail = (A.rhead + A.rcount) % RING_FRAMES;
    while (n) {
        uint32_t k = RING_FRAMES - tail;
        if (k > n) k = n;
        if (src) memcpy(A.ring + (size_t)tail * A.ch, src, (size_t)k * 2u * A.ch);
        else memset(A.ring + (size_t)tail * A.ch, 0, (size_t)k * 2u * A.ch);
        if (src) src += (size_t)k * A.ch;
        A.rcount += k;
        tail = (tail + k) % RING_FRAMES;
        n -= k;
    }
}

static void ring_drop(uint32_t n)
{
    if (n > A.rcount) n = A.rcount;
    A.rhead = (A.rhead + n) % RING_FRAMES;
    A.rcount -= n;
}

static void ring_trim(uint32_t n)
{
    if (A.rcount < n + FADE_FRAMES) return;
    for (uint32_t i = 0; i < FADE_FRAMES; i++) {
        int16_t *o = A.ring + (size_t)((A.rhead + i) % RING_FRAMES) * A.ch;
        int16_t *d = A.ring + (size_t)((A.rhead + n + i) % RING_FRAMES) * A.ch;
        float w = (float)(i + 1) / (float)(FADE_FRAMES + 1);
        for (uint32_t c = 0; c < A.ch; c++) d[c] = (int16_t)lrintf((float)o[c] * (1.0f - w) + (float)d[c] * w);
    }
    ring_drop(n);
}

__attribute__((noinline)) static void scale_frame(int16_t *o, const int16_t *src, float w)
{
    for (uint32_t c = 0; c < A.ch; c++) o[c] = (int16_t)lrintf((float)src[c] * w);
}

static void sync_locked(void)
{
    if (!A.virt && !A.wall) return;
    uint32_t now = A.clock(), dt = now - A.last_ms;
    if (dt == 0 || dt > 0x7fffffffu) return;
    A.last_ms = now;
    A.rem += (uint64_t)dt * A.rate;
    uint64_t fr = A.rem / 1000u;
    A.rem %= 1000u;
    if (!fr) return;
    if (!A.wall) {
        mix_locked((uint32_t)fr, NULL);
        return;
    }
    if (fr > RING_FRAMES) {
        uint32_t keep = A.rcount < FADE_FRAMES ? A.rcount : FADE_FRAMES;
        for (uint32_t i = 0; i < keep; i++) {
            int16_t *o = A.ring + (size_t)((A.rhead + A.rcount - keep + i) % RING_FRAMES) * A.ch;
            float w = (float)(keep - i) / (float)(keep + 1);
            scale_frame(o, o, w);
        }
        uint32_t room = RING_FRAMES - A.rcount;
        mix_locked((uint32_t)(fr - room), NULL);
        fr = room;
        A.fadein = FADE_FRAMES;
    }
    while (fr) {
        uint32_t n = fr > CHUNK_FRAMES ? CHUNK_FRAMES : (uint32_t)fr;
        mix_locked(n, A.acc);
        A.fs.rendered += n;
        to_s16(A.acc, n, A.pcm16);
        dump_pcm(A.pcm16, (size_t)n * 2u * A.ch);
        for (uint32_t i = 0; A.fadein && i < n; i++, A.fadein--) {
            float w = (float)(FADE_FRAMES - A.fadein + 1) / (float)(FADE_FRAMES + 1);
            for (uint32_t c = 0; c < A.ch; c++) A.pcm16[(size_t)i * A.ch + c] = (int16_t)lrintf((float)A.pcm16[(size_t)i * A.ch + c] * w);
        }
        ring_push(A.pcm16, n);
        fr -= n;
    }
}

static uint32_t wall_feed_locked(int16_t *out, uint32_t want)
{
    sync_locked();
    uint32_t got = want < A.rcount ? want : A.rcount;
    for (uint32_t done = 0; done < got;) {
        uint32_t k = RING_FRAMES - A.rhead;
        if (k > got - done) k = got - done;
        memcpy(out + (size_t)done * A.ch, A.ring + (size_t)A.rhead * A.ch, (size_t)k * 2u * A.ch);
        ring_drop(k);
        done += k;
    }
    A.fs.fed += want;
    if (got < want) {
        int16_t last[2] = {A.lastout[0], A.lastout[1]};
        if (got) for (uint32_t c = 0; c < A.ch; c++) last[c] = out[(size_t)(got - 1) * A.ch + c];
        memset(out + (size_t)got * A.ch, 0, (size_t)(want - got) * 2u * A.ch);
        uint32_t start = got > FADE_FRAMES ? got - FADE_FRAMES : 0, len = want - start, end;
        if (len > FADE_FRAMES) len = FADE_FRAMES;
        end = start + len;
        for (uint32_t j = start; j < end; j++) {
            float w = (float)(len - (j - start)) / (float)(len + 1);
            int16_t *o = out + (size_t)j * A.ch;
            scale_frame(o, j < got ? o : last, w);
        }
        ring_push(NULL, PRIME_FRAMES);
        A.fadein = FADE_FRAMES;
        A.fs.underruns++;
        A.fs.under_frames += want - got;
    } else if (A.rcount > PRIME_FRAMES + TRIM_SLACK) {
        uint32_t n = A.rcount - PRIME_FRAMES;
        if (n > TRIM_STEP) n = TRIM_STEP;
        ring_trim(n);
        A.fs.trims++;
        A.fs.trimmed += n;
    }
    if (want) for (uint32_t c = 0; c < A.ch; c++) A.lastout[c] = out[(size_t)(want - 1) * A.ch + c];
    A.fs.ring = A.rcount;
    if (A.rcount < A.fs.ring_min || A.fs.fed == want) A.fs.ring_min = A.rcount;
    if (A.rcount > A.fs.ring_max) A.fs.ring_max = A.rcount;
    return want;
}

#ifdef LOM_TEST_HOOKS
static void feed_report_locked(SDL_AudioStream *s)
{
    static FILE *f;
    static bool tried;
    if (!tried) {
        tried = true;
        const char *p = getenv("LOM_AUDIO_STATS");
        if (p && *p) f = fopen(p, "a");
        if (f) {
            SDL_AudioSpec sp;
            int sf = 0;
            SDL_GetAudioDeviceFormat(SDL_GetAudioStreamDevice(s), &sp, &sf);
            fprintf(f, "open driver %s device_freq %d device_ch %d sample_frames %d rate %u ch %u wall %d prime %u slack %u step %u\n",
                    SDL_GetCurrentAudioDriver(), sp.freq, sp.channels, sf, A.rate, A.ch, A.wall, PRIME_FRAMES, TRIM_SLACK, TRIM_STEP);
            fflush(f);
        }
    }
    if (!f) return;
    uint64_t now = SDL_GetTicksNS();
    if (now - A.report_ns < 5000000000ull) return;
    A.report_ns = now;
    double el = (double)(now - A.open_ns) / 1e9;
    fprintf(f, "t %.3f fed %llu rate %.5f cbs %llu max_gap_ms %.2f trims %u trimmed %llu underruns %u under_frames %llu ring %u ring_min %u ring_max %u\n",
            el, (unsigned long long)A.fs.fed, (double)A.fs.fed / (el * A.rate), (unsigned long long)A.fs.callbacks,
            (double)A.fs.max_gap_ns / 1e6, A.fs.trims, (unsigned long long)A.fs.trimmed, A.fs.underruns,
            (unsigned long long)A.fs.under_frames, A.fs.ring, A.fs.ring_min, A.fs.ring_max);
    fflush(f);
}

void lom_audio_feed_stats_get(lom_audio_feed_stats *o)
{
    memset(o, 0, sizeof *o);
    if (!A.m) return;
    SDL_LockMutex(A.m);
    *o = A.fs;
    SDL_UnlockMutex(A.m);
}

void lom_audio_test_hold(int on) { g_hold = on != 0; }

uint32_t lom_audio_test_feed(int16_t *out, uint32_t frames)
{
    if (!A.m) return 0;
    SDL_LockMutex(A.m);
    uint32_t n = A.open && A.wall && A.held ? wall_feed_locked(out, frames) : 0;
    SDL_UnlockMutex(A.m);
    return n;
}
#else
static void feed_report_locked(SDL_AudioStream *s) { (void)s; }
#endif

static void SDLCALL stream_cb(void *u, SDL_AudioStream *s, int add, int total)
{
    (void)u;
    (void)total;
    uint32_t bpf = 2u * A.ch;
    SDL_LockMutex(A.m);
    uint64_t now = SDL_GetTicksNS();
    if (A.last_cb_ns && now - A.last_cb_ns > A.fs.max_gap_ns) A.fs.max_gap_ns = now - A.last_cb_ns;
    A.last_cb_ns = now;
    A.fs.callbacks++;
    if (A.open && A.wall) {
        for (uint32_t want = add > 0 ? (uint32_t)add / bpf : 0; want;) {
            uint32_t k = want > CHUNK_FRAMES ? CHUNK_FRAMES : want;
            wall_feed_locked(A.pcm16, k);
            SDL_PutAudioStreamData(s, A.pcm16, (int)(k * bpf));
            want -= k;
        }
        feed_report_locked(s);
        SDL_UnlockMutex(A.m);
        return;
    }
    if (add > 0) A.fs.fed += (uint32_t)add / bpf;
    feed_report_locked(s);
    SDL_UnlockMutex(A.m);
    while (add > 0) {
        uint32_t fr = (uint32_t)add / bpf;
        if (fr == 0) break;
        if (fr > CHUNK_FRAMES) fr = CHUNK_FRAMES;
        SDL_LockMutex(A.m);
        if (!A.open || A.virt) {
            SDL_UnlockMutex(A.m);
            break;
        }
        mix_locked(fr, A.acc);
        to_s16(A.acc, fr, A.pcm16);
        SDL_UnlockMutex(A.m);
        dump_pcm(A.pcm16, fr * bpf);
        SDL_PutAudioStreamData(s, A.pcm16, (int)(fr * bpf));
        add -= (int)(fr * bpf);
    }
}

int lom_audio_open_ex(uint32_t rate, uint16_t channels, unsigned flags)
{
    if (rate < 8000 || rate > 192000 || channels < 1 || channels > 2) return LOM_E_ARG;
    if (!A.m) {
        A.m = SDL_CreateMutex();
        if (!A.m) return LOM_E_FAIL;
    }
    SDL_LockMutex(A.m);
    if (A.open) {
        SDL_UnlockMutex(A.m);
        return LOM_OK;
    }
    A.rate = rate;
    A.ch = channels;
    A.virt = (flags & LOM_AUDIO_VIRTUAL) != 0 || lom_tape_mode() != LOM_TAPE_OFF;
    A.wall = false;
    A.clock = A.clock ? A.clock : default_clock;
    A.rem = 0;
    A.mixed = 0;
    A.last_ms = A.clock();
    A.open = true;
    dump_init();
    sinc_build();
    SDL_UnlockMutex(A.m);
    if (lom_tape_mode() == LOM_TAPE_REPLAY) {
        if (!lom_tape_audio(LOM_TAPE_AUDIO_OPEN, 1)) {
            SDL_LockMutex(A.m);
            A.open = false;
            SDL_UnlockMutex(A.m);
            return LOM_E_FAIL;
        }
        return LOM_OK;
    }
    if (!A.virt) {
        SDL_AudioSpec sp = {SDL_AUDIO_S16, channels, (int)rate};
        SDL_AudioStream *st = NULL;
        prefer_wine_driver();
        if (SDL_InitSubSystem(SDL_INIT_AUDIO)) {
            st = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &sp, stream_cb, NULL);
            if (!st) SDL_QuitSubSystem(SDL_INIT_AUDIO);
        }
#ifdef SDL_PLATFORM_WINDOWS
        if (st) lom_log(LOM_LOG_INFO, "audio driver %s", SDL_GetCurrentAudioDriver());
        else lom_log(LOM_LOG_WARN, "audio did not open: %s", SDL_GetError());
#endif
        if (!st) {
            SDL_LockMutex(A.m);
            A.open = false;
            SDL_UnlockMutex(A.m);
            lom_tape_audio(LOM_TAPE_AUDIO_OPEN, 0);
            return LOM_E_FAIL;
        }
        SDL_LockMutex(A.m);
        A.st = st;
        A.wall = lom_tape_mode() == LOM_TAPE_OFF;
        A.rhead = A.rcount = 0;
        ring_push(NULL, PRIME_FRAMES);
        A.fadein = 0;
        A.lastout[0] = A.lastout[1] = 0;
        A.held = g_hold;
        memset(&A.fs, 0, sizeof A.fs);
        A.open_ns = A.report_ns = SDL_GetTicksNS();
        A.last_cb_ns = 0;
        A.rem = 0;
        A.last_ms = A.clock();
        SDL_UnlockMutex(A.m);
        if (!g_hold) SDL_ResumeAudioStreamDevice(st);
    }
    lom_tape_audio(LOM_TAPE_AUDIO_OPEN, 1);
    return LOM_OK;
}

int lom_audio_open(uint32_t rate, uint16_t channels) { return lom_audio_open_ex(rate, channels, 0); }

void lom_audio_close(void)
{
    if (!A.m) return;
    SDL_LockMutex(A.m);
    bool was = A.open;
    A.open = false;
    SDL_AudioStream *st = A.st;
    A.st = NULL;
    A.wall = false;
    SDL_UnlockMutex(A.m);
    if (was && st) {
        SDL_DestroyAudioStream(st);
        SDL_QuitSubSystem(SDL_INIT_AUDIO);
    }
}

void lom_audio_set_clock(uint32_t (*fn)(void))
{
    if (!A.m) A.m = SDL_CreateMutex();
    SDL_LockMutex(A.m);
    A.clock = fn ? fn : default_clock;
    if (A.open && (A.virt || A.wall)) A.last_ms = A.clock();
    SDL_UnlockMutex(A.m);
}

void lom_audio_set_focus(bool focused)
{
    if (!A.m) A.m = SDL_CreateMutex();
    SDL_LockMutex(A.m);
    sync_locked();
    A.unfocused = !focused;
    SDL_UnlockMutex(A.m);
}

uint32_t lom_audio_pull(void *out, uint32_t frames)
{
    if (!A.m || !out) return 0;
    uint32_t done = 0;
    while (done < frames) {
        uint32_t fr = frames - done;
        if (fr > CHUNK_FRAMES) fr = CHUNK_FRAMES;
        SDL_LockMutex(A.m);
        if (!A.open) {
            SDL_UnlockMutex(A.m);
            break;
        }
        mix_locked(fr, A.acc);
        to_s16(A.acc, fr, (int16_t *)out + (size_t)done * A.ch);
        SDL_UnlockMutex(A.m);
        dump_pcm((int16_t *)out + (size_t)done * A.ch, (size_t)fr * A.ch * 2);
        done += fr;
    }
    return done;
}

void lom_audio_stats_get(lom_audio_stats *o)
{
    memset(o, 0, sizeof *o);
    if (!A.m) return;
    SDL_LockMutex(A.m);
    o->voices = A.nvoices;
    o->pcm_live = (uint32_t)SDL_GetAtomicInt(&A.pcm_live);
    o->frames_mixed = A.mixed;
    o->open = A.open;
    o->virt = A.virt;
    SDL_UnlockMutex(A.m);
    const char *d = SDL_GetCurrentAudioDriver();
    if (d) SDL_strlcpy(o->driver, d, sizeof o->driver);
}

static void link_voice(lom_voice *v)
{
    v->id = ++A.next_id;
    v->next = A.head;
    if (A.head) A.head->prev = v;
    A.head = v;
    A.nvoices++;
}

static lom_voice *new_voice(pcm *p, const lom_audio_fmt *f, uint32_t freq)
{
    lom_voice *v = SDL_calloc(1, sizeof *v);
    if (!v) return NULL;
    v->p = p;
    v->fmt = *f;
    v->block = (uint32_t)f->channels * f->bits / 8u;
    v->frames = p->bytes / v->block;
    v->freq = freq;
    return v;
}

lom_voice *lom_voice_create(const lom_audio_fmt *f, uint32_t bytes)
{
    if (!f || !A.m || (f->bits != 8 && f->bits != 16) || f->channels < 1 || f->channels > 2) return NULL;
    if (f->rate < LOM_VOICE_MIN_RATE || f->rate > LOM_VOICE_MAX_RATE) return NULL;
    uint32_t block = (uint32_t)f->channels * f->bits / 8u;
    if (bytes < block) return NULL;
    bytes = (bytes + block - 1) / block * block;
    pcm *p = SDL_calloc(1, sizeof *p);
    if (!p) return NULL;
    p->data = SDL_malloc(bytes);
    if (!p->data) {
        SDL_free(p);
        return NULL;
    }
    memset(p->data, f->bits == 8 ? 0x80 : 0, bytes);
    p->bytes = bytes;
    SDL_SetAtomicInt(&p->refs, 1);
    SDL_AddAtomicInt(&A.pcm_live, 1);
    lom_voice *v = new_voice(p, f, f->rate);
    if (!v) {
        SDL_free(p->data);
        SDL_free(p);
        return NULL;
    }
    SDL_LockMutex(A.m);
    recalc(v);
    link_voice(v);
    TRACE("create id=%u rate=%u ch=%u bits=%u bytes=%u", v->id, f->rate, f->channels, f->bits, bytes);
    SDL_UnlockMutex(A.m);
    return v;
}

lom_voice *lom_voice_duplicate(lom_voice *s)
{
    if (!s || !A.m) return NULL;
    SDL_LockMutex(A.m);
    sync_locked();
    SDL_AddAtomicInt(&s->p->refs, 1);
    lom_voice *v = new_voice(s->p, &s->fmt, s->freq);
    if (!v) {
        SDL_AddAtomicInt(&s->p->refs, -1);
        SDL_UnlockMutex(A.m);
        return NULL;
    }
    v->vol = s->vol;
    v->pan = s->pan;
    v->global_focus = s->global_focus;
    recalc(v);
    link_voice(v);
    SDL_UnlockMutex(A.m);
    return v;
}

void lom_voice_release(lom_voice *v)
{
    if (!v || !A.m) return;
    SDL_LockMutex(A.m);
    sync_locked();
    if (v->prev) v->prev->next = v->next;
    else A.head = v->next;
    if (v->next) v->next->prev = v->prev;
    A.nvoices--;
    SDL_UnlockMutex(A.m);
    if (SDL_AddAtomicInt(&v->p->refs, -1) == 1) {
        SDL_free(v->p->data);
        SDL_free(v->p);
        SDL_AddAtomicInt(&A.pcm_live, -1);
    }
    SDL_free(v);
}

int lom_voice_lock(lom_voice *v, uint32_t off, uint32_t len, void **p1, uint32_t *n1, void **p2, uint32_t *n2)
{
    if (!v || !p1 || !n1 || off >= v->p->bytes || len > v->p->bytes) return LOM_E_ARG;
    if (A.virt || A.wall) {
        SDL_LockMutex(A.m);
        sync_locked();
        SDL_UnlockMutex(A.m);
    }
    uint32_t a = v->p->bytes - off;
    if (a > len) a = len;
    *p1 = v->p->data + off;
    *n1 = a;
    TRACE("lock id=%u off=%u len=%u", v->id, off, len);
    if (p2) *p2 = len > a ? v->p->data : NULL;
    if (n2) *n2 = len - a;
    return LOM_OK;
}

int lom_voice_unlock(lom_voice *v, void *p1, uint32_t n1, void *p2, uint32_t n2)
{
#ifdef LOM_TEST_HOOKS
    if (g_ring && v && p1) {
        uint32_t o = (uint32_t)((uint8_t *)p1 - v->p->data);
        uint32_t hd[5] = {v->id, o, n1, n2, (uint32_t)(A.mixed & 0xffffffffu)};
        fwrite(hd, 4, 5, g_ring);
        fwrite(p1, 1, n1, g_ring);
        if (p2 && n2) fwrite(p2, 1, n2, g_ring);
        fflush(g_ring);
    }
#else
    (void)p1;
    (void)n1;
    (void)p2;
    (void)n2;
#endif
    return v ? LOM_OK : LOM_E_ARG;
}

int lom_voice_play(lom_voice *v, unsigned flags)
{
    if (!v) return LOM_E_ARG;
    SDL_LockMutex(A.m);
    sync_locked();
    v->looping = (flags & LOM_VOICE_LOOP) != 0;
    v->playing = true;
    TRACE("play id=%u loop=%d pos=%u", v->id, v->looping, (uint32_t)(v->pos >> 32));
    SDL_UnlockMutex(A.m);
    return LOM_OK;
}

int lom_voice_stop(lom_voice *v)
{
    if (!v) return LOM_E_ARG;
    SDL_LockMutex(A.m);
    sync_locked();
    v->playing = false;
    TRACE("stop id=%u", v->id);
    SDL_UnlockMutex(A.m);
    return LOM_OK;
}

uint32_t lom_voice_status(lom_voice *v)
{
    if (!v) return 0;
    SDL_LockMutex(A.m);
    sync_locked();
    uint32_t s = v->playing ? LOM_STATUS_PLAYING | (v->looping ? LOM_STATUS_LOOPING : 0u) : 0u;
    uint32_t id = v->id;
    SDL_UnlockMutex(A.m);
    return lom_tape_audio(id, s);
}

int lom_voice_position(lom_voice *v, uint32_t *play, uint32_t *write)
{
    if (!v) return LOM_E_ARG;
    SDL_LockMutex(A.m);
    sync_locked();
    uint32_t pl = (uint32_t)(v->pos >> 32) * v->block;
    uint32_t wr = pl;
    if (v->playing) wr = (pl + (v->fmt.rate / WRITE_LEAD_DIV) * v->block) % v->p->bytes;
    TRACE("pos id=%u play=%u write=%u", v->id, pl, wr);
    SDL_UnlockMutex(A.m);
    if (play) *play = pl;
    if (write) *write = wr;
    return LOM_OK;
}

int lom_voice_set_position(lom_voice *v, uint32_t bytes)
{
    if (!v || bytes >= v->p->bytes) return LOM_E_ARG;
    SDL_LockMutex(A.m);
    sync_locked();
    v->pos = (uint64_t)(bytes / v->block) << 32;
    v->wrapped = false;
    SDL_UnlockMutex(A.m);
    return LOM_OK;
}

int lom_voice_set_volume_mdb(lom_voice *v, int mdb)
{
    if (!v || mdb < -10000 || mdb > 0) return LOM_E_ARG;
    SDL_LockMutex(A.m);
    sync_locked();
    v->vol = mdb;
    recalc(v);
    TRACE("vol id=%u mdb=%d", v->id, mdb);
    SDL_UnlockMutex(A.m);
    return LOM_OK;
}

void lom_voice_set_global_focus(lom_voice *v, bool on)
{
    if (!v) return;
    SDL_LockMutex(A.m);
    sync_locked();
    v->global_focus = on;
    SDL_UnlockMutex(A.m);
}

int lom_voice_set_pan(lom_voice *v, int pan)
{
    if (!v || pan < -10000 || pan > 10000) return LOM_E_ARG;
    SDL_LockMutex(A.m);
    sync_locked();
    v->pan = pan;
    recalc(v);
    SDL_UnlockMutex(A.m);
    return LOM_OK;
}

int lom_voice_set_frequency(lom_voice *v, uint32_t hz)
{
    if (!v) return LOM_E_ARG;
    if (hz == 0) hz = v->fmt.rate;
    if (hz < LOM_VOICE_MIN_RATE || hz > LOM_VOICE_MAX_RATE) return LOM_E_ARG;
    SDL_LockMutex(A.m);
    sync_locked();
    v->freq = hz;
    SDL_UnlockMutex(A.m);
    return LOM_OK;
}

uint32_t lom_voice_frequency(lom_voice *v) { return v ? v->freq : 0; }
int lom_voice_volume_mdb(lom_voice *v) { return v ? v->vol : 0; }
int lom_voice_pan(lom_voice *v) { return v ? v->pan : 0; }
uint32_t lom_voice_bytes(lom_voice *v) { return v ? v->p->bytes : 0; }
