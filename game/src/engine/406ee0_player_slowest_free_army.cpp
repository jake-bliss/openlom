#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/army_orders.h"
#include "../../include/lom/types/army_unit.h"
#include "../../include/lom/types/c_g3efind.h"
struct G1AM6G : Map {
    int player_slowest_free_army(int pl);
};
int G1AM6G::player_slowest_free_army(int pl)
{
    int hi = table.max_used;
    int lo = table.first_dynamic;
    int best = 999999;
    int bi = -1;
    int out;
    Player *p = (pl < 0 || pl >= 16) ? 0 : &g_state.players[pl];
    if (p == 0) return -1;
    if ((char *)p + (5928) == 0) return -1;
    for (int i = lo; i <= hi; i++) {
        Entity *e = g_state.map.table.get(i);
        if (e != 0 && e->class_id == 0) {
            ((G3EFind *)((char *)p + (5928)))->list_find_id(&out, i);
            if (out < 0) {
                if (((ArmyUnit *)e)->f407d50() == 0 && e->owner == pl) {
                    int v = ((ArmyUnit *)e)->army_speed();
                    if (v < best) {
                        bi = i;
                        best = v;
                    }
                }
            }
        }
    }
    return bi;
}
