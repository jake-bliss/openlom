#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/army_orders.h"
struct G1AN61 {
    int f407d50() __asm__("__ZN4G1BT32combat_unit_blocked_flags_407d50Ev");
    int f5071c0(int) __asm__("__ZN5G11Ia25army_is_visible_to_playerEi");
};
int __stdcall army_get_nearest_enemy_at_loc(int owner, int loc)
{
    int hi = g_state.map.table.max_used;
    int best = -1;
    int bd = owner;
    for (int i = g_state.map.table.first_dynamic; i <= hi; i++) {
        Entity *e = g_state.map.table.get(i);
        if (e != 0 && e->class_id == 0 && e->owner != owner && ((G1AN61 *)e)->f407d50() == 0 && ((G1AN61 *)e)->f5071c0(owner) != 0) {
            int d;
            if (best == -1) {
                d = g_state.map.dist_sq(e->location, loc);
            } else {
                d = g_state.map.dist_sq(e->location, loc);
                if (bd <= d) continue;
            }
            bd = d;
            best = i;
        }
    }
    return best;
}
