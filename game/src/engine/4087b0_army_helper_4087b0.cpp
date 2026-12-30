#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct Q {
    int a() __asm__("__ZN4G1BT32combat_unit_blocked_flags_407d50Ev");
    int b() __asm__("__ZN6ArmySl17army_slot0_420620Ev");
    int c() __asm__("__Z16gate_state_not_7v");
    int d(Entity *) __asm__("__ZN5G11Ah24army_flag29_clear_506110EP5G11Ag");
    void e(int) __asm__("__ZN7A4176d014army_tu_4176d0Ei");
};
struct QG {
    void m(int *, int) __asm__("__ZN7G1CRuns19path_pool_next_stepEPii");
};
extern QG path_step_pool;
void __stdcall army_helper_4087b0(Entity *a)
{
    if (PF(a, int, 2184) < 0)
        return;
    Entity *e = g_state.find(PF(a, int, 2208), 0);
    if (e == 0)
        return;
    if (((Q *)e)->a() || (((Q *)e)->b() && ((Q *)e)->c()) || !((Q *)a)->d(e)) {
        ((Q *)a)->e(0);
        return;
    }
    if (e->location == PF(a, int, 2204))
        return;
    int dist = g_state.map.chebyshev(PF(a, int, 2204), e->location);
    int n = 0;
    int t = PF(a, int, 2184);
    while (t >= 0) {
        n++;
        path_step_pool.m(&t, 0);
    }
    if (dist > (n >> 1))
        ((Q *)a)->e(0);
}
