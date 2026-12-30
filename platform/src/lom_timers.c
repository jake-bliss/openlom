#include "lom_platform.h"
#include "lom_timer.h"
#include <SDL3/SDL.h>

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
        lom_paced_remove(t);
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
    lom_paced_start(t, timer_paced_main);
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
    if (t->paced) lom_paced_remove(t);
    SDL_LockMutex(t->m);
    t->stop = true;
    SDL_BroadcastCondition(t->c);
    SDL_UnlockMutex(t->m);
    SDL_WaitThread(t->t, NULL);
    SDL_DestroyCondition(t->c);
    SDL_DestroyMutex(t->m);
    SDL_free(t);
}
