#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct Q {
    int dead() __asm__("__ZN4G1BT32combat_unit_blocked_flags_407d50Ev");
    int p506110(Entity *) __asm__("__ZN5G11Ah24army_flag29_clear_506110EP5G11Ag");
};
int __stdcall army_find_attacker_of(int id)
{
    int best_id = -1;
    int best_d;
    Entity *a = g_state.find(id, 0);
    if (a == 0 || ((Q *)a)->dead())
        return -1;
    int hi = g_state.map.table.max_used;
    for (int i = g_state.map.table.first_dynamic; i <= hi; i++) {
        Entity *e = g_state.map.table.get(i);
        if (e && e->class_id == 0 && e->owner != a->owner && !((Q *)e)->dead() && ((Q *)a)->p506110(e) && PF(e, int, 224) == id) {
            if (best_id == -1) {
                best_id = i;
                best_d = g_state.map.dist_sq(e->location, a->location);
            } else {
                int d = g_state.map.dist_sq(e->location, a->location);
                if (d < best_d) {
                    best_id = i;
                    best_d = d;
                }
            }
        }
    }
    return best_id;
}
