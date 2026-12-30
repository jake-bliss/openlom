#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/army_unit.h"
#include "../../include/lom/types/army_order.h"
struct Q {
    int dead() __asm__("__ZN4G1BT32combat_unit_blocked_flags_407d50Ev");
    int p506110(Entity *) __asm__("__ZN5G11Ah24army_flag29_clear_506110EP5G11Ag");
};
struct ArmyH : ArmyUnit {
    void army_dispatch_target_403c50(Entity *a);
    int nearest(int) __asm__("__lom_abi_b59a4afc61");
};
void ArmyH::army_dispatch_target_403c50(Entity *a)
{
    Entity *e = g_state.find(((ArmyOrder *)this)->target, 0);
    if (e == 0 || ((Q *)e)->dead()) {
        ((ArmyUnit *)this)->army_end_order_and_hold_here(a);
        return;
    }
    if (((ArmyOrder *)this)->f0c < 0) {
        lom_cst(8, &(((ArmyOrder *)this)->f0c),  (nearest(((ArmyOrder *)this)->target)));
        if (((ArmyOrder *)this)->f0c < 0) {
            if (((ArmyUnit *)this)->army_helper_403880(a) != 0)
                return;
            ((ArmyUnit *)this)->army_strike_403a90(a);
            return;
        }
        ((ArmyUnit *)this)->army_pursue_403920(a);
        return;
    }
    Entity *t = g_state.find(((ArmyOrder *)this)->f0c, 0);
    if (t != 0 && !((Q *)t)->dead() && ((Q *)a)->p506110(t) && PF(t, int, 224) == ((ArmyOrder *)this)->target) {
        ((ArmyUnit *)this)->army_pursue_403920(a);
        return;
    }
    lom_cst(8, &(((ArmyOrder *)this)->f0c),  (-1));
}
