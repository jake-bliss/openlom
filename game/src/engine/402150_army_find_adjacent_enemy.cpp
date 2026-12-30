#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct Q {
    int a() __asm__("__ZN4G1BT32combat_unit_blocked_flags_407d50Ev");
    int b(Entity *) __asm__("__ZN5G11Ah24army_flag29_clear_506110EP5G11Ag");
};
Entity * __stdcall army_find_adjacent_enemy(Entity *a, int id)
{
    Entity *best = 0;
    int bd = 8;
    for (int d = 0; d < 8; d++) {
        int n = g_state.map.neighbours[a->location * 8 + d];
        if (n == a->location)
            continue;
        Entity *e = g_state.map.loc_find_of_class(n, 0);
        if (e == 0 || e->owner == a->owner || ((Q *)e)->a() || !((Q *)a)->b(e))
            continue;
        if (e->id == id)
            return e;
        int dd = (PF(a, int, 136) - d) & 7;
        if (dd > 4)
            dd = 8 - dd;
        if (dd < bd) {
            best = e;
            bd = dd;
        }
    }
    return best;
}
