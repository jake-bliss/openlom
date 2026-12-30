#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/army_orders.h"
struct __attribute__((aligned(8))) G1AR74 {
    unsigned a;
    char lom_gap_0[4]; unsigned flags;
};
extern int combat_attacker_player;
struct G1AM74 : Map {
    int map_nearest_loc_407380(int pl);
};
int G1AM74::map_nearest_loc_407380(int pl)
{
    int mask = (pl != combat_attacker_player) ? 0x800 : 0x400;
    int n = loc_count;
    int bd = 999999;
    int i = 0;
    int best = -1;
    if (n > 0) {
        do {
            if (((G1AR74 *)locs)[i].flags & mask) {
                int d = g_state.map.dist_sq(i, n / 2);
                if (d < bd) {
                    bd = d;
                    best = i;
                }
            }
            n = loc_count;
            i++;
        } while (i < n);
    }
    return best;
}
