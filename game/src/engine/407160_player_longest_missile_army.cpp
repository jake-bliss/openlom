#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/army_orders.h"
#include "../../include/lom/types/army_unit.h"
struct G1AM71 : Map {
    int player_longest_missile_army(int pl, int p2);
};
int G1AM71::player_longest_missile_army(int pl, int p2)
{
    int hi = table.max_used;
    int lo = table.first_dynamic;
    int best = -1;
    int bi = -1;
    Player *p = (pl < 0 || pl >= 16) ? 0 : &g_state.players[pl];
    if (p == 0) return -1;
    if ((char *)p + 0x15e0 == 0) return -1;
    for (int i = lo;; i++) {
        if (i > hi) return bi;
        Entity *e = g_state.map.table.get(i);
        if (e != 0 && e->class_id == 0) {
            if (p2 == -1) {
                if (((ArmyUnit *)e)->f407d50() == 0 && e->owner == pl && ((ArmyUnit *)e)->f4205e0() != 0) {
                    int v = ((ArmyUnit *)e)->f420600();
                    if (v > best) {
                        bi = i;
                        best = v;
                    }
                }
            } else {
                if (((ArmyUnit *)e)->f407d50() == 0 && ((ArmyUnit *)e)->army_is_visible_to_player(p2) != 0 && e->owner == pl && ((ArmyUnit *)e)->f4205e0() != 0) {
                    int v = ((ArmyUnit *)e)->f420600();
                    if (v > best) {
                        bi = i;
                        best = v;
                    }
                }
            }
        }
    }
}
