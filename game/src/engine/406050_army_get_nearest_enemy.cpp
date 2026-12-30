#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/army_orders.h"
struct G1AN6 {
    int f407d50() __asm__("__ZN4G1BT32combat_unit_blocked_flags_407d50Ev");
    int f506110(Entity *) __asm__("__ZN5G11Ah24army_flag29_clear_506110EP5G11Ag");
};
int __stdcall army_get_nearest_enemy(int id)
{
    int best = -1;
    Entity *a = g_state.find(id, 0);
    if (a == 0 || ((G1AN6 *)a)->f407d50() != 0) return -1;
    int hi = g_state.map.table.max_used;
    int i = g_state.map.table.first_dynamic;
    if (i > hi) return best;
    int bd = hi;
    for (; i <= hi; i++) {
        Entity *e = g_state.map.table.get(i);
        if (e != 0 && e->class_id == 0 && e->owner != a->owner && ((G1AN6 *)e)->f407d50() == 0 && ((G1AN6 *)a)->f506110(e) != 0) {
            int d;
            if (best == -1) {
                d = g_state.map.dist_sq(e->location, a->location);
            } else {
                d = g_state.map.dist_sq(e->location, a->location);
                if (bd <= d) continue;
            }
            best = i;
            bd = d;
        }
    }
    return best;
}
