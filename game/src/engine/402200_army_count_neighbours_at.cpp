#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct Q {
    int a() __asm__("__ZN4G1BT32combat_unit_blocked_flags_407d50Ev");
    int b(Entity *) __asm__("__ZN5G11Ah24army_flag29_clear_506110EP5G11Ag");
};
void __stdcall army_count_neighbours_at(Entity *a, int loc, int *c1, int *c2, int *c3)
{
    *c1 = 0;
    *c2 = 0;
    *c3 = 0;
    for (int d = 0; d < 8; d++) {
        int n = g_state.map.neighbours[loc * 8 + d];
        if (n == loc) {
            ++*c3;
            continue;
        }
        Entity *e = g_state.map.loc_find_of_class(n, 0);
        if (e != 0 && !((Q *)e)->a() && ((Q *)a)->b(e)) {
            if (e->owner == a->owner)
                ++*c1;
            else
                ++*c2;
        }
        if (g_state.map.loc_step(loc, d, PF(a, int, 168)) == loc)
            ++*c3;
    }
}
