#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/army_orders.h"
#include "../../include/lom/types/c_g1bt.h"
struct G1AM6B : Map {
    int player_armies_center_loc(int owner, int cls);
};
int G1AM6B::player_armies_center_loc(int owner, int cls)
{
    int hi = table.max_used;
    int sy = 0;
    int n = 0;
    int sx = 0;
    int sl = 0;
    for (int i = table.first_dynamic; i <= hi; i++) {
        Entity *e = g_state.map.table.get(i);
        if (e != 0 && e->class_id == 0 && e->owner == owner && ((G1BT *)e)->combat_unit_blocked_flags_407d50() == 0 && (cls == -1 || PF(e, char, 2360) == cls)) {
            n++;
            sl += e->location;
            sx += e->location % g_state.map.lw;
            sy += e->location / g_state.map.lw;
        }
    }
    if (n < 1) return -1;
    return g_state.map.loc_index(sx / n, sy / n);
}
