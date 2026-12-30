#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/army_unit.h"
#include "../../include/lom/types/c_G9Ct.h"
#include "../../include/lom/types/army_order.h"
struct QM : G9Ct {
};
struct ArmyH : ArmyUnit {
    void army_helper_403e10(Entity *a);
};
void ArmyH::army_helper_403e10(Entity *a)
{
    if (a->location == ((ArmyOrder *)this)->dest) {
        lom_cst(8, &(((ArmyOrder *)this)->kind),  (0xd));
        return;
    }
    int d = g_state.map.direction(a->location, ((ArmyOrder *)this)->dest);
    if (d == 8) {
        ((ArmyUnit *)this)->army_reset_order_to_idle(a);
        return;
    }
    int dist = g_state.map.chebyshev(a->location, ((ArmyOrder *)this)->dest);
    if (!((QM *)&g_state.map)->map_loc_free_for_terrain_mask(((ArmyOrder *)this)->dest, PF(a, int, 168)) && dist < 3) {
        int l = a->location;
        lom_cst(8, &(((ArmyOrder *)this)->kind),  (0xd));
        lom_cst(8, &(((ArmyOrder *)this)->dest),  (l));
        return;
    }
    ((ArmyUnit *)this)->army_step_407fd0_2(a, 0, dist, d, 3, ((ArmyOrder *)this)->dest);
}
