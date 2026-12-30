#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/nfield.h"
#ifdef __LP64__
struct __attribute__((aligned(8))) Self {
    Entity *building_get_city();
char lom_gap_0[8]; };
Entity *Self::building_get_city()
{
    Entity *a = g_state.find(PF(this, int, 256), 2);
    Entity *r = g_state.find(PF(this, int, 256), 3);
    while (a) {
        volatile int *q = &(*(int *)((char *)(void *)((lom_iptr)(a) | 0) + (256)));
        Entity *b = g_state.find(*q, 2);
        r = g_state.find(*q, 3);
        a = b;
    }
    return r;
}
#else
struct Self {
    void building_get_city();
};
void Self::building_get_city()
{
    Entity *a = g_state.find(PF(this, int, 0x80), 2);
    g_state.find(PF(this, int, 0x80), 3);
    while (a) {
        volatile int *q = &LOM_NAT(a, BldgC, int, 0x80);
        Entity *b = g_state.find(*q, 2);
        g_state.find(*q, 3);
        a = b;
    }
}
#endif
