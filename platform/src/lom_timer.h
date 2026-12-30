#ifndef LOM_TIMER_H
#define LOM_TIMER_H

#include "lom_platform.h"
#include <SDL3/SDL.h>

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

void lom_paced_start(lom_timer *t, SDL_ThreadFunction run);
void lom_paced_remove(lom_timer *t);

#endif
