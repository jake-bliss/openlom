#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/army_orders.h"
#include "../../include/lom/types/army_unit.h"
struct G1AM6F : Map {
    int player_armies_average_speed(int pl);
};
int G1AM6F::player_armies_average_speed(int pl)
{
    int hi = table.max_used;
    int lo = table.first_dynamic;
    int n = 0;
    int sum = 0;
    Player *p = (pl < 0 || pl >= 16) ? 0 : &g_state.players[pl];
    if (p == 0) return 0;
    if ((char *)p + 0x15e0 == 0) return 0;
    for (int i = lo; i <= hi; i++) {
        Entity *e = g_state.map.table.get(i);
        if (e != 0 && e->class_id == 0 && ((ArmyUnit *)e)->f407d50() == 0 && e->owner == pl) {
            sum += ((ArmyUnit *)e)->army_speed();
            n++;
        }
    }
    if (n == 0) return 0;
    return sum / n;
}
