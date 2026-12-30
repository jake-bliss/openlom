#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/army_unit.h"
#include "../../include/lom/types/c_G9Ct.h"
#include "../../include/lom/types/army_order.h"
struct QM : G9Ct {
};
struct ArmyH : ArmyUnit {
    void army_helper_404520(Entity *a);
};
void ArmyH::army_helper_404520(Entity *a)
{
    int d = g_state.map.direction(a->location, ((ArmyOrder *)this)->dest);
    int dist = g_state.map.chebyshev(a->location, ((ArmyOrder *)this)->dest);
    if (!((QM *)&g_state.map)->map_loc_free_for_terrain_mask(((ArmyOrder *)this)->dest, PF(a, int, 168)) && dist < 2) {
        ((ArmyUnit *)this)->army_attack_target_if_in_range(a);
        return;
    }
    ((ArmyUnit *)this)->army_step_407fd0_2(a, 0, dist, d, 0, ((ArmyOrder *)this)->dest);
}
