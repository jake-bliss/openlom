#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/c_G9Ct.h"
struct Q : G9Ct {
};
struct __attribute__((aligned(8))) Rec8 {
    int a;
    char lom_gap_0[4]; unsigned flags;
};
extern int combat_attacker_player;
struct ArmyH : ArmyA {
    int army_helper_4073f0(Entity *a, int skip);
};
int ArmyH::army_helper_4073f0(Entity *a, int skip)
{
    int mask = (a->owner != combat_attacker_player) ? 0x800 : 0x400;
    int bd = 999999;
    int best = -1;
    for (int i = 0; i < PF(this, int, 192); i++) {
        if (PF(this, Rec8 *, 184)[i].flags & mask) {
            if (((Q *)a)->go(i)) {
                int d = g_state.map.dist_sq(i, a->location);
                if (d < bd && i != skip) {
                    bd = d;
                    best = i;
                }
            }
        }
    }
    return best;
}
