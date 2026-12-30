#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/army_orders.h"
#include "../../include/lom/types/c_g1bt.h"
struct G1AM6A : Map {
    int player_count_armies(int owner);
};
int G1AM6A::player_count_armies(int owner)
{
    int hi = table.max_used;
    int n = 0;
    for (int i = table.first_dynamic; i <= hi; i++) {
        Entity *e = g_state.map.table.get(i);
        if (e != 0 && e->class_id == 0 && e->owner == owner && ((G1BT *)e)->combat_unit_blocked_flags_407d50() == 0) n++;
    }
    return n;
}
