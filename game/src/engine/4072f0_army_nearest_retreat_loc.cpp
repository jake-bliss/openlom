#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/army_orders.h"
#include "../../include/lom/types/c_G9Ct.h"
struct __attribute__((aligned(8))) G1AR73 {
    unsigned a;
    char lom_gap_0[4]; unsigned flags;
};
extern int combat_attacker_player;
struct G1AA73 : G9Ct {
};
struct G1AM73 : Map {
    int army_nearest_retreat_loc(Entity *a);
};
int G1AM73::army_nearest_retreat_loc(Entity *a)
{
    int mask = (a->owner != combat_attacker_player) ? 0x800 : 0x400;
    int bd = 999999;
    int best = -1;
    for (int i = 0; i < loc_count; i++) {
        if (((G1AR73 *)locs)[i].flags & mask) {
            if (((G1AA73 *)a)->go(i) != 0) {
                int d = g_state.map.dist_sq(i, a->location);
                if (d < bd) {
                    bd = d;
                    best = i;
                }
            }
        }
    }
    return best;
}
