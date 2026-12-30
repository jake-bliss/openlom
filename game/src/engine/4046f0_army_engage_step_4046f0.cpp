#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/army_unit.h"
#include "../../include/lom/types/c_G9Ct.h"
#include "../../include/lom/types/army_order.h"
extern int g_555148;
struct Qm : G9Ct {
};
struct ArmyH : ArmyUnit {
    void army_engage_step_4046f0(Entity *a);
};
void ArmyH::army_engage_step_4046f0(Entity *a)
{
    Entity *t = g_state.find(((ArmyOrder *)this)->target, 0);
    if (t == 0 || ((ArmyUnit *)t)->f407d50() != 0 || ((ArmyUnit *)a)->army_flag29_clear_506110(t) == 0) {
        ((ArmyUnit *)this)->army_end_order_and_hold_here(a);
        return;
    }
    int range, lim;
    if (((ArmyUnit *)t)->f4205e0() != 0) {
        range = ((ArmyUnit *)t)->f420600();
        lim = range;
    } else {
        range = 1;
        lim = g_555148;
    }
    int d = g_state.map.chebyshev(a->location, t->location);
    if (d < lim) {
        if (PF(t, int, 224) != a->id)
            goto approach;
        ((ArmyUnit *)this)->army_helper_404520(a);
    }
    if (PF(t, int, 224) == a->id) {
        ((ArmyUnit *)this)->army_helper_404520(a);
        return;
    }
    {
        int dir = g_state.map.direction(a->location, t->location);
        d = g_state.map.chebyshev(a->location, t->location);
        if (((Qm *)&g_state.map)->map_loc_free_for_terrain_mask(((ArmyOrder *)this)->dest, PF(a, int, 168)) != 0 || d >= 2) {
            ((ArmyUnit *)this)->army_step_407fd0_2(a, t, d, dir, range, t->location);
            return;
        }
    }
approach:
    ((ArmyUnit *)this)->army_attack_target_if_in_range(a);
}
