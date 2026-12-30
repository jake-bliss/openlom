#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/army_unit.h"
#include "../../include/lom/types/army_order.h"
extern int g_555148;
struct ArmyH : ArmyUnit {
    int army_helper_4042b0(Entity *a);
};
int ArmyH::army_helper_4042b0(Entity *a)
{
    Entity *e = g_state.find(((ArmyOrder *)this)->f0c, 0);
    if (e != 0 && (~e->flags & 0x100) && !((ArmyUnit *)e)->army_flag_bit10_407d60_3() && !((ArmyUnit *)e)->army_flag_bit11_407d80_3()) {
        int r;
        if (((ArmyUnit *)a)->f4205e0())
            r = ((ArmyUnit *)a)->f420600();
        else
            r = g_555148;
        if (g_state.map.chebyshev(a->location, e->location) > r)
            return 0;
        lom_cst(8, &(((ArmyOrder *)this)->kind),  (2));
        lom_cst(8, &(((ArmyOrder *)this)->target),  ((lom_cld(8, &((ArmyOrder *)this)->f0c))));
        lom_cst(8, &(((ArmyOrder *)this)->dest),  (-1));
        return 1;
    }
    ((ArmyUnit *)this)->army_end_order_and_hold_here(a);
    lom_cst(8, &(((ArmyOrder *)this)->f0c),  (-1));
    return 1;
}
