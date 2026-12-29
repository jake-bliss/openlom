#include "lom_platform.h"
#include "lom_internal.h"
#include <SDL3/SDL.h>
#ifdef __APPLE__
#include <malloc/malloc.h>
#endif
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAPE_VERSION 2u
#define TAPE_HDR 12u
#define REC_HDR 5u
#define LOG_FIRST 40u
#define PACED_MAX 16
#define PACED_WAIT_MS 5000u

static struct {
    bool init;
    FILE *tape;
    int mode;
    uint32_t tick_base, tick_origin;
    uint32_t seq;
    SDL_Mutex *tape_lock;
    uint8_t *rbuf;
    size_t rlen, rpos;
    uint32_t rseq;
    bool diverged, exhausted;
    uint32_t last_tick, exhaust_now;
    uint32_t run_val, run_site, run_cnt, flushed_at;
    uint32_t tick_miss, fallback_now, fallback_base;
    bool live_fallback;
    SDL_AtomicInt game_tick;
    uint64_t consumed, divergences, digest_ok, digest_bad, input_replayed, audio_replayed, frame_digests;
    char first[160], last[160];
    int log_level;
    char exe_name[260];
    SDL_Mutex *timer_lock;
    struct lom_timer *paced[PACED_MAX];
    SDL_AtomicInt paced_n;
    SDL_ThreadID paced_owner;
} C;

static SDL_AtomicInt g_frames;
static void (*g_on_frame)(void);

struct lom_mutex { SDL_Mutex *m; };

struct lom_event {
    SDL_Mutex *m;
    SDL_Condition *c;
    bool manual, set;
#ifndef __APPLE__
    int waiting;
#endif
};

struct lom_thread {
    SDL_Thread *t;
    int (*fn)(void *);
    void *user;
    int status;
};

struct lom_timer {
    SDL_Thread *t;
    SDL_Mutex *m;
    SDL_Condition *c;
    bool stop, detached, paced, fire, unpaced;
    uint32_t period, next;
    lom_timer_cb cb;
    void *user;
    SDL_ThreadID id;
};

static void put32(uint8_t *p, uint32_t v) { for (int i = 0; i < 4; i++) p[i] = (uint8_t)(v >> (8 * i)); }
static void put64(uint8_t *p, uint64_t v) { for (int i = 0; i < 8; i++) p[i] = (uint8_t)(v >> (8 * i)); }
static uint32_t get32(const uint8_t *p) { return p[0] | (uint32_t)p[1] << 8 | (uint32_t)p[2] << 16 | (uint32_t)p[3] << 24; }
static uint64_t get64(const uint8_t *p) { return get32(p) | (uint64_t)get32(p + 4) << 32; }

static int payload_len(uint8_t tag)
{
    switch (tag) {
    case LOM_REC_INPUT: return 28;
    case LOM_REC_TICK: return 12;
    case LOM_REC_RAND: return 8;
    case LOM_REC_DIGEST: return 16;
    case LOM_REC_AUDIO: return 12;
    case LOM_REC_FILESIZE: return 8;
    case LOM_REC_FILETIME: return 8;
    }
    return -1;
}

static void write_rec(uint8_t tag, const uint8_t *pl, int n)
{
    uint8_t h[REC_HDR];
    h[0] = tag;
    put32(h + 1, C.seq++);
    fwrite(h, 1, REC_HDR, C.tape);
    fwrite(pl, 1, (size_t)n, C.tape);
}

static void flush_run_locked(void)
{
    if (!C.run_cnt) return;
    uint8_t p[12];
    put32(p, C.run_val);
    put32(p + 4, C.run_site);
    put32(p + 8, C.run_cnt);
    write_rec(LOM_REC_TICK, p, 12);
    C.run_cnt = 0;
}

static void rec_locked(uint8_t tag, const uint8_t *pl, int n)
{
    flush_run_locked();
    write_rec(tag, pl, n);
    fflush(C.tape);
}

static void rec(uint8_t tag, const uint8_t *pl, int n, bool flush)
{
    SDL_LockMutex(C.tape_lock);
    rec_locked(tag, pl, n);
    if (flush) fflush(C.tape);
    SDL_UnlockMutex(C.tape_lock);
}

enum { REP_OK, REP_MISMATCH, REP_EOF };

typedef struct {
    uint8_t tag;
    uint8_t p[32];
} trec;

static int rep_peek_locked(trec *r)
{
    if (C.rpos + REC_HDR > C.rlen) return REP_EOF;
    r->tag = C.rbuf[C.rpos];
    int n = payload_len(r->tag);
    if (n < 0 || C.rpos + REC_HDR + (size_t)n > C.rlen) return REP_EOF;
    memcpy(r->p, C.rbuf + C.rpos + REC_HDR, (size_t)n);
    return REP_OK;
}

static void rep_take_locked(void)
{
    C.rpos += REC_HDR + (size_t)payload_len(C.rbuf[C.rpos]);
    C.rseq++;
    C.consumed++;
}

static void diverge_locked(const char *fmt, ...)
{
    char b[160];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(b, sizeof b, fmt, ap);
    va_end(ap);
    C.diverged = true;
    C.divergences++;
    if (!C.first[0]) SDL_strlcpy(C.first, b, sizeof C.first);
    SDL_strlcpy(C.last, b, sizeof C.last);
    uint64_t n = C.divergences;
    if (n <= LOG_FIRST || (n & (n - 1)) == 0) SDL_Log("tape divergence %llu: %s", (unsigned long long)n, b);
}

static int rep_expect_locked(uint8_t tag, trec *r)
{
    int st = rep_peek_locked(r);
    if (st == REP_EOF) return REP_EOF;
    if (r->tag == tag) return REP_OK;
    diverge_locked("expected tag %d, tape has %d at record %u (record not consumed)", tag, r->tag, C.rseq);
    return REP_MISMATCH;
}

static bool load_tape(const char *path)
{
    FILE *f = fopen(path, "rb");
    if (!f) return false;
    fseek(f, 0, SEEK_END);
    long n = ftell(f);
    fseek(f, 0, SEEK_SET);
    if (n < (long)TAPE_HDR) { fclose(f); return false; }
    uint8_t *b = SDL_malloc((size_t)n);
    if (!b || fread(b, 1, (size_t)n, f) != (size_t)n) { SDL_free(b); fclose(f); return false; }
    fclose(f);
    if (memcmp(b, "LOMTAPE", 8) != 0 || get32(b + 8) != TAPE_VERSION) { SDL_free(b); return false; }
    size_t pos = TAPE_HDR;
    uint32_t seq = 0;
    for (;;) {
        if (pos + REC_HDR > (size_t)n) break;
        int pl = payload_len(b[pos]);
        if (pl < 0 || pos + REC_HDR + (size_t)pl > (size_t)n || get32(b + pos + 1) != seq) break;
        pos += REC_HDR + (size_t)pl;
        seq++;
    }
    C.rbuf = b;
    C.rlen = pos;
    C.rpos = TAPE_HDR;
    return true;
}

int lom_core_init(const lom_config *cfg)
{
    if (C.init) return LOM_E_FAIL;
    if (cfg->record_path && cfg->replay_path) return LOM_E_ARG;
    C.tape_lock = SDL_CreateMutex();
    C.timer_lock = SDL_CreateMutex();
    if (!C.tape_lock || !C.timer_lock) goto fail;
    if (cfg->record_path) {
        C.tape = fopen(cfg->record_path, "wb");
        if (!C.tape) {
            SDL_Log("tape record: cannot create %s", cfg->record_path);
            goto fail;
        }
        uint8_t h[TAPE_HDR];
        memcpy(h, "LOMTAPE", 8);
        put32(h + 8, TAPE_VERSION);
        fwrite(h, 1, TAPE_HDR, C.tape);
        fflush(C.tape);
        C.mode = LOM_TAPE_RECORD;
    } else if (cfg->replay_path) {
        if (!load_tape(cfg->replay_path)) {
            SDL_Log("tape replay: cannot use %s (missing, short, bad magic or not format version %u)", cfg->replay_path, TAPE_VERSION);
            goto fail;
        }
        C.mode = LOM_TAPE_REPLAY;
    }
    C.tick_base = (uint32_t)SDL_GetTicks();
    C.tick_origin = cfg->ticks_origin;
    C.last_tick = cfg->ticks_origin;
    if (cfg->exe_name) SDL_strlcpy(C.exe_name, cfg->exe_name, sizeof C.exe_name);
    C.log_level = LOM_LOG_INFO;
    C.init = true;
    return LOM_OK;
fail:
    if (C.tape) fclose(C.tape);
    if (C.tape_lock) SDL_DestroyMutex(C.tape_lock);
    if (C.timer_lock) SDL_DestroyMutex(C.timer_lock);
    memset(&C, 0, sizeof C);
    return LOM_E_FAIL;
}

void lom_core_shutdown(void)
{
    if (C.tape) {
        flush_run_locked();
        fclose(C.tape);
    }
    SDL_free(C.rbuf);
    SDL_SetAtomicInt(&g_frames, 0);
    if (C.tape_lock) SDL_DestroyMutex(C.tape_lock);
    if (C.timer_lock) SDL_DestroyMutex(C.timer_lock);
    memset(&C, 0, sizeof C);
}

void lom_core_frame_done(void)
{
    SDL_AddAtomicInt(&g_frames, 1);
    if (g_on_frame) g_on_frame();
}

void lom_core_on_frame(void (*fn)(void)) { g_on_frame = fn; }

static void (*g_on_script_error)(const char *);

void lom_core_on_script_error(void (*fn)(const char *text)) { g_on_script_error = fn; }

void lom_core_script_error(const char *text)
{
    if (g_on_script_error) g_on_script_error(text);
}

uint64_t lom_frame_count(void) { return (uint64_t)(uint32_t)SDL_GetAtomicInt(&g_frames); }

int lom_tape_mode(void) { return C.mode; }

const char *lom_core_exe_name(void) { return C.exe_name; }

uint32_t lom_core_now(void) { return (uint32_t)SDL_GetTicks() - C.tick_base + C.tick_origin; }

uint32_t lom_core_stamp(void) { return C.mode == LOM_TAPE_OFF ? lom_core_now() : lom_ticks_peek(); }

#define TICK_MISS_LIMIT 512u
#define FLUSH_MS 100u

static uint32_t ticks_value(uint32_t site)
{
    uint32_t v, now = lom_core_now();
    if (C.mode == LOM_TAPE_REPLAY) {
        trec r;
        SDL_LockMutex(C.tape_lock);
        if (!C.exhausted) {
            int st = rep_expect_locked(LOM_REC_TICK, &r);
            if (st == REP_OK) {
                if (get32(r.p + 4) != site) diverge_locked("tick site %u, tape has site %u at record %u (consumed)", site, get32(r.p + 4), C.rseq);
                uint32_t tv = get32(r.p);
                if (C.diverged && (int32_t)(tv - C.last_tick) < 0) tv = C.last_tick;
                C.last_tick = tv;
                uint32_t cnt = get32(r.p + 8);
                if (cnt > 1) put32(C.rbuf + C.rpos + REC_HDR + 8, cnt - 1);
                else rep_take_locked();
                C.tick_miss = 0;
                C.live_fallback = false;
                SDL_UnlockMutex(C.tape_lock);
                return C.last_tick;
            }
            if (st == REP_MISMATCH) {
                if (!C.live_fallback && ++C.tick_miss >= TICK_MISS_LIMIT) {
                    C.live_fallback = true;
                    C.fallback_now = now;
                    C.fallback_base = C.last_tick;
                    diverge_locked("clock frozen for %u reads behind tag %d, falling back to live time", C.tick_miss, C.rbuf[C.rpos]);
                }
                v = C.live_fallback ? C.fallback_base + (now - C.fallback_now) : C.last_tick;
                if (C.live_fallback) C.last_tick = v;
                SDL_UnlockMutex(C.tape_lock);
                return v;
            }
            C.exhausted = true;
            C.exhaust_now = now;
        }
        v = C.last_tick + (now - C.exhaust_now);
        SDL_UnlockMutex(C.tape_lock);
        return v;
    }
    if (C.mode == LOM_TAPE_RECORD) {
        SDL_LockMutex(C.tape_lock);
        if (C.run_cnt && C.run_val == now && C.run_site == site) {
            C.run_cnt++;
        } else {
            flush_run_locked();
            C.run_val = now;
            C.run_site = site;
            C.run_cnt = 1;
        }
        if (now - C.flushed_at >= FLUSH_MS) {
            flush_run_locked();
            fflush(C.tape);
            C.flushed_at = now;
        }
        SDL_UnlockMutex(C.tape_lock);
    }
    return now;
}

static void paced_fire(uint32_t v)
{
    SDL_LockMutex(C.timer_lock);
    for (int i = 0; i < SDL_GetAtomicInt(&C.paced_n); i++) {
        lom_timer *t = C.paced[i];
        if ((int32_t)(v - t->next) < 0) continue;
        t->next += t->period;
        if ((int32_t)(t->next - v) <= 0) t->next = v + t->period;
        SDL_LockMutex(t->m);
        if (!t->stop) {
            t->fire = true;
            SDL_BroadcastCondition(t->c);
            uint64_t until = SDL_GetTicks() + PACED_WAIT_MS;
            while (t->fire && !t->stop) {
                uint64_t now = SDL_GetTicks();
                if (now >= until) {
                    SDL_Log("lom timer: callback still running after %u ms at tick %u, continuing unpaced", PACED_WAIT_MS, v);
                    t->unpaced = true;
                    int n = SDL_GetAtomicInt(&C.paced_n);
                    C.paced[i] = C.paced[n - 1];
                    SDL_SetAtomicInt(&C.paced_n, n - 1);
                    i--;
                    SDL_BroadcastCondition(t->c);
                    break;
                }
                SDL_WaitConditionTimeout(t->c, t->m, (int32_t)(until - now));
            }
        }
        SDL_UnlockMutex(t->m);
    }
    SDL_UnlockMutex(C.timer_lock);
}

static void paced_remove(lom_timer *t)
{
    SDL_LockMutex(C.timer_lock);
    int n = SDL_GetAtomicInt(&C.paced_n);
    for (int i = 0; i < n; i++)
        if (C.paced[i] == t) {
            C.paced[i] = C.paced[n - 1];
            SDL_SetAtomicInt(&C.paced_n, n - 1);
            break;
        }
    SDL_UnlockMutex(C.timer_lock);
}

uint32_t lom_ticks_site(uint32_t site)
{
    uint32_t v = ticks_value(site);
    SDL_SetAtomicInt(&C.game_tick, (int)v);
    if (SDL_GetAtomicInt(&C.paced_n) && SDL_GetCurrentThreadID() == C.paced_owner) paced_fire(v);
    return v;
}

uint32_t lom_ticks_ms(void) { return lom_ticks_site(LOM_TICK_ANY); }

uint32_t lom_ticks_peek(void) { return C.mode == LOM_TAPE_OFF ? lom_core_now() : (uint32_t)SDL_GetAtomicInt(&C.game_tick); }

void lom_sleep_ms(uint32_t ms) { SDL_Delay(C.mode == LOM_TAPE_REPLAY ? (ms ? 1 : 0) : ms); }

uint32_t lom_rand_observe(uint32_t site, uint32_t value)
{
    if (C.mode == LOM_TAPE_REPLAY) {
        trec r;
        uint32_t out = value;
        SDL_LockMutex(C.tape_lock);
        if (rep_expect_locked(LOM_REC_RAND, &r) == REP_OK) {
            if (get32(r.p) != site) diverge_locked("rand site %u, tape has site %u at record %u", site, get32(r.p), C.rseq);
            out = get32(r.p + 4);
            rep_take_locked();
        }
        SDL_UnlockMutex(C.tape_lock);
        return out;
    }
    if (C.mode == LOM_TAPE_RECORD) {
        uint8_t p[8];
        put32(p, site);
        put32(p + 4, value);
        rec(LOM_REC_RAND, p, 8, false);
    }
    return value;
}

int64_t lom_tape_i64(uint8_t tag, int64_t value)
{
    if (C.mode == LOM_TAPE_REPLAY) {
        trec r;
        int64_t out = value;
        SDL_LockMutex(C.tape_lock);
        if (rep_expect_locked(tag, &r) == REP_OK) {
            out = (int64_t)get64(r.p);
            rep_take_locked();
        }
        SDL_UnlockMutex(C.tape_lock);
        return out;
    }
    if (C.mode == LOM_TAPE_RECORD) {
        uint8_t p[8];
        put64(p, (uint64_t)value);
        rec(tag, p, 8, false);
    }
    return value;
}

static void digest(uint32_t kind, uint32_t index, uint64_t hash)
{
    if (C.mode == LOM_TAPE_RECORD) {
        uint8_t p[16];
        put32(p, kind);
        put32(p + 4, index);
        put64(p + 8, hash);
        SDL_LockMutex(C.tape_lock);
        rec_locked(LOM_REC_DIGEST, p, 16);
        fflush(C.tape);
        if (kind == 1) C.frame_digests++;
        SDL_UnlockMutex(C.tape_lock);
    } else if (C.mode == LOM_TAPE_REPLAY) {
        trec r;
        SDL_LockMutex(C.tape_lock);
        if (kind == 1) C.frame_digests++;
        if (rep_expect_locked(LOM_REC_DIGEST, &r) == REP_OK) {
            uint32_t k = get32(r.p), i = get32(r.p + 4);
            uint64_t h = get64(r.p + 8);
            if (k == kind && i == index && h == hash) {
                C.digest_ok++;
            } else {
                C.digest_bad++;
                diverge_locked("digest kind %u index %u hash %016llx, tape has kind %u index %u hash %016llx", kind, index,
                               (unsigned long long)hash, k, i, (unsigned long long)h);
            }
            rep_take_locked();
        }
        SDL_UnlockMutex(C.tape_lock);
    }
}

void lom_state_digest(uint32_t turn, uint64_t hash) { digest(0, turn, hash); }

void lom_frame_digest(uint32_t frame, uint64_t hash) { digest(1, frame, hash); }

void lom_tape_input_record(const lom_tape_input_ev *ev, uint64_t frame_seq)
{
    if (C.mode != LOM_TAPE_RECORD) return;
    uint8_t p[28];
    put32(p, (uint32_t)frame_seq);
    put32(p + 4, ev->kind);
    put32(p + 8, (uint32_t)ev->a);
    put32(p + 12, (uint32_t)ev->b);
    put32(p + 16, (uint32_t)ev->c);
    put32(p + 20, (uint32_t)ev->d);
    put32(p + 24, (uint32_t)ev->e);
    rec(LOM_REC_INPUT, p, 28, true);
}

bool lom_tape_input_poll(uint64_t frame_seq, lom_tape_input_ev *out)
{
    if (C.mode != LOM_TAPE_REPLAY) return false;
    trec r;
    bool got = false;
    SDL_LockMutex(C.tape_lock);
    if (rep_peek_locked(&r) == REP_OK && r.tag == LOM_REC_INPUT && get32(r.p) <= (uint32_t)frame_seq) {
        out->kind = get32(r.p + 4);
        out->a = (int32_t)get32(r.p + 8);
        out->b = (int32_t)get32(r.p + 12);
        out->c = (int32_t)get32(r.p + 16);
        out->d = (int32_t)get32(r.p + 20);
        out->e = (int32_t)get32(r.p + 24);
        rep_take_locked();
        C.input_replayed++;
        got = true;
    }
    SDL_UnlockMutex(C.tape_lock);
    return got;
}

uint32_t lom_tape_audio(uint32_t voice, uint32_t status)
{
    if (C.mode == LOM_TAPE_REPLAY) {
        trec r;
        uint32_t out = status;
        SDL_LockMutex(C.tape_lock);
        if (rep_expect_locked(LOM_REC_AUDIO, &r) == REP_OK) {
            if (get32(r.p) != voice) diverge_locked("audio voice %u, tape has voice %u at record %u", voice, get32(r.p), C.rseq);
            out = get32(r.p + 4);
            rep_take_locked();
            C.audio_replayed++;
        }
        SDL_UnlockMutex(C.tape_lock);
        return out;
    }
    if (C.mode == LOM_TAPE_RECORD) {
        uint8_t p[12];
        put32(p, voice);
        put32(p + 4, status);
        put32(p + 8, (uint32_t)SDL_GetAtomicInt(&C.game_tick));
        rec(LOM_REC_AUDIO, p, 12, true);
    }
    return status;
}

void lom_tape_stats_get(lom_tape_stats *out)
{
    memset(out, 0, sizeof *out);
    out->mode = C.mode;
    if (!C.tape_lock || C.mode == LOM_TAPE_OFF) return;
    SDL_LockMutex(C.tape_lock);
    out->records = C.mode == LOM_TAPE_RECORD ? C.seq : C.consumed;
    out->divergences = C.divergences;
    out->digest_ok = C.digest_ok;
    out->digest_bad = C.digest_bad;
    out->input_replayed = C.input_replayed;
    out->audio_replayed = C.audio_replayed;
    out->frame_digests = C.frame_digests;
    out->diverged = C.diverged;
    out->exhausted = C.exhausted;
    SDL_strlcpy(out->first, C.first, sizeof out->first);
    SDL_strlcpy(out->last, C.last, sizeof out->last);
    SDL_UnlockMutex(C.tape_lock);
}

lom_mutex *lom_mutex_create(void)
{
    lom_mutex *m = SDL_calloc(1, sizeof *m);
    if (!m) return NULL;
    m->m = SDL_CreateMutex();
    if (!m->m) { SDL_free(m); return NULL; }
    return m;
}

void lom_mutex_lock(lom_mutex *m) { SDL_LockMutex(m->m); }
void lom_mutex_unlock(lom_mutex *m) { SDL_UnlockMutex(m->m); }

void lom_mutex_destroy(lom_mutex *m)
{
    if (!m) return;
    SDL_DestroyMutex(m->m);
    SDL_free(m);
}

lom_event *lom_event_create(bool manual_reset, bool initial)
{
    lom_event *e = SDL_calloc(1, sizeof *e);
    if (!e) return NULL;
    e->m = SDL_CreateMutex();
    e->c = SDL_CreateCondition();
    if (!e->m || !e->c) {
        if (e->m) SDL_DestroyMutex(e->m);
        if (e->c) SDL_DestroyCondition(e->c);
        SDL_free(e);
        return NULL;
    }
    e->manual = manual_reset;
    e->set = initial;
    return e;
}

void lom_event_set(lom_event *e)
{
    SDL_LockMutex(e->m);
    e->set = true;
    if (e->manual) SDL_BroadcastCondition(e->c);
    else SDL_SignalCondition(e->c);
    SDL_UnlockMutex(e->m);
}

void lom_event_reset(lom_event *e)
{
    SDL_LockMutex(e->m);
    e->set = false;
    SDL_UnlockMutex(e->m);
}

bool lom_event_wait(lom_event *e, int32_t timeout_ms)
{
    bool ok;
    SDL_LockMutex(e->m);
#ifndef __APPLE__
    e->waiting++;
#endif
    if (timeout_ms < 0) {
        while (!e->set) SDL_WaitCondition(e->c, e->m);
    } else {
        uint64_t end = SDL_GetTicksNS() + (uint64_t)timeout_ms * 1000000ull;
        while (!e->set) {
            uint64_t now = SDL_GetTicksNS();
            if (now >= end) break;
            uint64_t left = (end - now + 999999ull) / 1000000ull;
            SDL_WaitConditionTimeout(e->c, e->m, left > 0x7fffffff ? 0x7fffffff : (int32_t)left);
        }
    }
    ok = e->set;
#ifndef __APPLE__
    e->waiting--;
#endif
    if (ok && !e->manual) e->set = false;
    SDL_UnlockMutex(e->m);
    return ok;
}

void lom_event_destroy(lom_event *e)
{
    if (!e) return;
#ifndef __APPLE__
    SDL_LockMutex(e->m);
    int waiting = e->waiting;
    SDL_UnlockMutex(e->m);
    if (waiting) return;
#endif
    SDL_DestroyCondition(e->c);
    SDL_DestroyMutex(e->m);
    SDL_free(e);
}

static int SDLCALL thread_main(void *p)
{
    lom_thread *t = p;
    t->status = t->fn(t->user);
    return t->status;
}

lom_thread *lom_thread_start(int (*fn)(void *), void *user)
{
    lom_thread *t = SDL_calloc(1, sizeof *t);
    if (!t) return NULL;
    t->fn = fn;
    t->user = user;
    t->t = SDL_CreateThread(thread_main, "lom", t);
    if (!t->t) { SDL_free(t); return NULL; }
    return t;
}

int lom_thread_join(lom_thread *t)
{
    int st = 0;
    if (!t) return LOM_E_ARG;
    SDL_WaitThread(t->t, &st);
    SDL_free(t);
    return st;
}

static void timer_wall(lom_timer *t)
{
    uint64_t period = (uint64_t)t->period * 1000000ull;
    uint64_t next = SDL_GetTicksNS() + period;
    while (!t->stop) {
        uint64_t now = SDL_GetTicksNS();
        if (now < next) {
            uint64_t left = (next - now + 999999ull) / 1000000ull;
            SDL_WaitConditionTimeout(t->c, t->m, (int32_t)left);
            continue;
        }
        next += period;
        if (next <= now) next = now + period;
        SDL_UnlockMutex(t->m);
        t->cb(t->user);
        SDL_LockMutex(t->m);
    }
}

static int SDLCALL timer_main(void *p)
{
    lom_timer *t = p;
    SDL_LockMutex(t->m);
    timer_wall(t);
    bool detached = t->detached;
    SDL_UnlockMutex(t->m);
    if (detached) {
        SDL_DestroyCondition(t->c);
        SDL_DestroyMutex(t->m);
        SDL_free(t);
    }
    return 0;
}

static int SDLCALL timer_paced_main(void *p)
{
    lom_timer *t = p;
    SDL_LockMutex(t->m);
    while (!t->stop) {
        if (!t->fire) {
            if (t->unpaced) break;
            SDL_WaitCondition(t->c, t->m);
            continue;
        }
        SDL_UnlockMutex(t->m);
        t->cb(t->user);
        SDL_LockMutex(t->m);
        t->fire = false;
        SDL_BroadcastCondition(t->c);
    }
    timer_wall(t);
    t->fire = false;
    SDL_BroadcastCondition(t->c);
    bool detached = t->detached;
    SDL_UnlockMutex(t->m);
    if (detached) {
        paced_remove(t);
        SDL_DestroyCondition(t->c);
        SDL_DestroyMutex(t->m);
        SDL_free(t);
    }
    return 0;
}

lom_timer *lom_timer_start(uint32_t period_ms, lom_timer_cb cb, void *user)
{
    if (!cb || !period_ms) return NULL;
    lom_timer *t = SDL_calloc(1, sizeof *t);
    if (!t) return NULL;
    t->period = period_ms;
    t->cb = cb;
    t->user = user;
    t->m = SDL_CreateMutex();
    t->c = SDL_CreateCondition();
    if (C.init && C.mode != LOM_TAPE_OFF) {
        SDL_LockMutex(C.timer_lock);
        int n = SDL_GetAtomicInt(&C.paced_n);
        SDL_ThreadID me = SDL_GetCurrentThreadID();
        if (!C.paced_owner) C.paced_owner = me;
        if (n < PACED_MAX && C.paced_owner == me) {
            t->paced = true;
            t->next = lom_ticks_peek() + period_ms;
        }
        if (t->paced && t->m && t->c) t->t = SDL_CreateThread(timer_paced_main, "lom-timer", t);
        if (t->t) {
            C.paced[n] = t;
            SDL_SetAtomicInt(&C.paced_n, n + 1);
        }
        SDL_UnlockMutex(C.timer_lock);
        if (!t->paced) SDL_Log("lom timer: started off the pacing thread or past %d paced timers, this one follows wall time", PACED_MAX);
    }
    if (!t->paced && t->m && t->c) t->t = SDL_CreateThread(timer_main, "lom-timer", t);
    if (!t->t) {
        if (t->m) SDL_DestroyMutex(t->m);
        if (t->c) SDL_DestroyCondition(t->c);
        SDL_free(t);
        return NULL;
    }
    t->id = SDL_GetThreadID(t->t);
    return t;
}

void lom_timer_stop(lom_timer *t)
{
    if (!t) return;
    if (SDL_GetCurrentThreadID() == t->id) {
        SDL_LockMutex(t->m);
        t->stop = true;
        t->detached = true;
        SDL_UnlockMutex(t->m);
        SDL_DetachThread(t->t);
        return;
    }
    if (t->paced) paced_remove(t);
    SDL_LockMutex(t->m);
    t->stop = true;
    SDL_BroadcastCondition(t->c);
    SDL_UnlockMutex(t->m);
    SDL_WaitThread(t->t, NULL);
    SDL_DestroyCondition(t->c);
    SDL_DestroyMutex(t->m);
    SDL_free(t);
}

#ifdef __APPLE__
void *lom_alloc(size_t bytes, bool zero) { (void)zero; return SDL_calloc(1, bytes ? bytes : 1); }
void lom_free(void *p) { SDL_free(p); }
size_t lom_block_size(const void *p) { return malloc_size(p); }
#else
typedef struct lom_block { struct lom_block *next; const void *p; size_t bytes; } lom_block;
static lom_block *g_blocks[1 << 16];
static SDL_SpinLock g_blocks_lock;

static lom_block **block_slot(const void *p)
{
    lom_block **at = &g_blocks[((uintptr_t)p >> 4) & 0xffff];
    while (*at && (*at)->p != p) at = &(*at)->next;
    return at;
}

void *lom_alloc(size_t bytes, bool zero)
{
    (void)zero;
    void *p = SDL_calloc(1, bytes ? bytes : 1);
    lom_block *b = p ? SDL_malloc(sizeof *b) : NULL;
    if (!b) { SDL_free(p); return NULL; }
    SDL_LockSpinlock(&g_blocks_lock);
    lom_block **at = block_slot(p);
    if (*at) { (*at)->bytes = bytes; SDL_free(b); }
    else { *b = (lom_block){NULL, p, bytes}; *at = b; }
    SDL_UnlockSpinlock(&g_blocks_lock);
    return p;
}

void lom_free(void *p)
{
    if (!p) return;
    SDL_LockSpinlock(&g_blocks_lock);
    lom_block **at = block_slot(p), *b = *at;
    if (b) *at = b->next;
    SDL_UnlockSpinlock(&g_blocks_lock);
    SDL_free(b);
    SDL_free(p);
}

static bool block_bytes(const void *p, size_t *bytes)
{
    SDL_LockSpinlock(&g_blocks_lock);
    lom_block *b = *block_slot(p);
    if (b) *bytes = b->bytes;
    SDL_UnlockSpinlock(&g_blocks_lock);
    return b != NULL;
}

size_t lom_block_size(const void *p)
{
    size_t bytes;
    return block_bytes(p, &bytes) ? bytes : 0;
}

static size_t vec_cookie_bytes(const void *a, size_t *bytes)
{
    for (size_t cookie = 8; cookie <= 16; cookie += 8)
        if (block_bytes((const char *)a - cookie, bytes)) return cookie;
    SDL_Log("lom: %p is not an array from new[]", a);
    abort();
}

size_t lom_vec_cookie(const void *a)
{
    size_t bytes;
    return vec_cookie_bytes(a, &bytes);
}

size_t lom_vec_elsize(const void *a)
{
    size_t bytes, cookie = vec_cookie_bytes(a, &bytes), count = *(const size_t *)((const char *)a - 8);
    return count ? (bytes - cookie) / count : 0;
}

void *lom_array_new(size_t bytes) __asm__("_Znam");
void *lom_array_new(size_t bytes) { void *p = lom_alloc(bytes, false); if (!p) abort(); return p; }
void lom_array_delete(void *p) __asm__("_ZdaPv");
void lom_array_delete(void *p) { lom_free(p); }
void lom_array_delete_sized(void *p, size_t bytes) __asm__("_ZdaPvm");
void lom_array_delete_sized(void *p, size_t bytes) { (void)bytes; lom_free(p); }
#endif

void lom_guid(uint8_t out[16])
{
    for (int i = 0; i < 4; i++) {
        uint32_t w = lom_rand_observe(0x47554944u + (uint32_t)i, SDL_rand_bits());
        memcpy(out + i * 4, &w, 4);
    }
    out[6] = (uint8_t)((out[6] & 0x0f) | 0x40);
    out[8] = (uint8_t)((out[8] & 0x3f) | 0x80);
}

bool lom_point_in_ltrb(int left, int top, int right, int bottom, int x, int y)
{
    return x >= left && x < right && y >= top && y < bottom;
}

void lom_set_log_level(int min_level) { C.log_level = min_level; }

void lom_log(int level, const char *fmt, ...)
{
    char b[512];
    va_list ap;
    if (level < C.log_level) return;
    va_start(ap, fmt);
    vsnprintf(b, sizeof b, fmt, ap);
    va_end(ap);
    SDL_Log("[%d] %s", level, b);
}

static long g_cnt[32];
static const char *const g_cnt_name[32] = {"od", "od_f38_0", "od_f40_0", "od_m0", "od_mnz", "d3e30", "d4cf0", "imp", "imp_gate", "imp_nopc", "imp_nopix", "imp_zerowh", "imp_blit", "k16", "key", "shade", "oth", "k16_nopal", "px", "px_k16", "px_key", "px_shade", "d4d20", "imp_pieces"};
void lom_cnt_add(int id, long n)
{
    static unsigned long long last;
    static int on = -1;
    unsigned long long now;
    if (on < 0) on = getenv("LOM_TRACE_LOC") != NULL;
    if (!on) return;
    g_cnt[id & 31] += n;
    now = SDL_GetTicks();
    if (now - last >= 1000) {
        char b[512];
        int i, o = 0;
        last = now;
        for (i = 0; i < 24; i++) o += snprintf(b + o, sizeof b - o, " %s=%ld", g_cnt_name[i], g_cnt[i]);
        SDL_Log("[1] sprcnt t=%llu%s", now / 1000, b);
    }
}

void lom_message_box(const char *title, const char *text)
{
    const char *off = getenv("LOM_T3_HEADLESS"), *driver = getenv("SDL_VIDEODRIVER");
    if ((off && off[0] && off[0] != '0') || (driver && !SDL_strcasecmp(driver, "dummy"))) {
        lom_log(LOM_LOG_INFO, "message box: %s: %s", title ? title : "", text ? text : "");
        return;
    }
    SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION, title ? title : "", text ? text : "", NULL);
}

void lom_names_full(int capacity)
{
    char text[200];
    SDL_snprintf(text, sizeof text, "The script name table is full (%d names). Too many mods are loaded. The game will close.", capacity);
    fprintf(stderr, "%s\n", text);
    lom_message_box("Lords of Magic", text);
    fflush(NULL);
    _Exit(3);
}

void lom_trunc_note(unsigned long v, const char *file, int line)
{
    static struct { const char *f; int l; } seen[256];
    static int n;
    for (int i = 0; i < n; i++)
        if (seen[i].f == file && seen[i].l == line)
            return;
    if (n < 256) {
        seen[n].f = file;
        seen[n].l = line;
        n++;
    }
    fprintf(stderr, "lom trunc %s:%d val=%lx\n", file, line, v);
}

void *lom_byte_at(void *p, long off)
{
    return (char *)p + off;
}

void *lom_wide_at(void *p, long off)
{
    return (char *)p + off;
}
