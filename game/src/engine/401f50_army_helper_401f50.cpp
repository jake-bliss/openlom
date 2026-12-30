#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/army_unit.h"
#include "../../include/lom/types/army_order.h"
#ifdef __LP64__
#include "../../include/lom/lp64.h"
#include "lom_enhanced.h"
#endif
struct ArmyH : ArmyUnit {
    void army_helper_401f50(Entity *a);
};
void ArmyH::army_helper_401f50(Entity *a)
{
    Entity *b;
    if (((ArmyUnit *)a)->army_current_unit_is_ranged()) {
        b = g_state.find(((ArmyOrder *)this)->f0c, 0);
        if (b != 0 && !((ArmyUnit *)b)->f407d50()) {
            int ao = a->owner;
            if (b->owner != ao && ((ArmyUnit *)b)->army_is_visible_to_player(ao)) {
#ifdef __LP64__
                if (PF(a, int, 184) > 0 && (PF(a, int, 176) > 0 || !lom_fix(FIX_ARCHER_RELOAD)))
#else
                if (PF(a, int, 184) > 0)
#endif
                    return;
                lom_cst(8, &(((ArmyOrder *)this)->target),  ((lom_cld(8, &((ArmyOrder *)this)->f0c))));
                ((ArmyUnit *)this)->army_helper_402330(a);
                return;
            }
        }
    }
    ((ArmyUnit *)this)->army_reset_order_to_idle(a);
    ((ArmyUnit *)this)->army_helper_401730(a);
}
