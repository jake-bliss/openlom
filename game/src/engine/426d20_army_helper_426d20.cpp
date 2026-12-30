#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/army_unit.h"
extern char path_step_pool[];
extern int *g_5ae970;
struct Wk {
    int path_pool_next_step(int *, int) __asm__("__ZN7G1CRuns19path_pool_next_stepEPii");
    void f4279a0(int) __asm__("__ZN3Buf18army_helper_4279a0Ei");
};
struct ArmyH : ArmyUnit {
    int army_helper_426d20();
    void f4176d0(int) __asm__("__ZN7A4176d014army_tu_4176d0Ei");
};
int ArmyH::army_helper_426d20()
{
    if (f538 < 0)
        return 0;
    Entity *t = g_state.lookup_army(f54c, 0x2f);
    if (t == 0 || t->owner != owner) {
        f4176d0(0);
        return 1;
    }
    int pos = f538;
    int cur = pos;
    Wk *w = (Wk *)&path_step_pool;
    int step = w->path_pool_next_step(&cur, 0);
    int v = g_5ae970[step + location * 8];
    if (step != 8) {
    top:
        if (cur >= 0) {
            pos = cur;
            step = w->path_pool_next_step(&cur, 0);
            v = g_5ae970[step + v * 8];
            if (v != t->location && step != 8)
                goto top;
        }
    }
    if (v == t->location) {
        w->f4279a0(pos);
        f548 = v;
        return 1;
    }
    return 0;
}
