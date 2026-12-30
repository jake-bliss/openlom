#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/army_unit.h"
#include "../../include/lom/types/army_order.h"
extern Map g_5ae958;
extern GameState g_5aa12c;
struct E2 : Entity {
};
struct Self : ArmyUnit {
    void army_order_move_to_dest(E2 *e);
};
void Self::army_order_move_to_dest(E2 *e)
{
    if (e->location == ((ArmyOrder *)this)->dest) {
        if (((ArmyOrder *)this)->kind == 0x32 && g_5aa12c.f47c9e0_call(e->owner)) {
            if (((ArmyUnit *)e)->army_find_ally_407a10() != 0)
                return;
        }
        army_helper_403c30_2(e);
        return;
    }
    int a = g_5ae958.direction(e->location, ((ArmyOrder *)this)->dest);
    int b = g_5ae958.chebyshev(e->location, ((ArmyOrder *)this)->dest);
    if (g_5ae958.map_loc_free_for_terrain_mask(((ArmyOrder *)this)->dest, PF(e, int, 168)) == 0 && b < 3) {
        army_helper_403c30_2(e);
        return;
    }
    army_step_407fd0_3(e, 0, b, a, 0, ((ArmyOrder *)this)->dest);
}
