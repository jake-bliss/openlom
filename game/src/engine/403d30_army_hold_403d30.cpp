#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/army_unit.h"
#include "../../include/lom/types/army_order.h"
struct Q {
    int dead() __asm__("__ZN4G1BT32combat_unit_blocked_flags_407d50Ev");
    int p506110(Entity *) __asm__("__ZN5G11Ah24army_flag29_clear_506110EP5G11Ag");
};
struct Qs {
    void f404f90(Entity *, Entity *) __asm__("__lom_abi_8fcc0efec9");
};
struct ArmyH : ArmyUnit {
    void army_hold_403d30(Entity *a);
};
void ArmyH::army_hold_403d30(Entity *a)
{
    Entity *t = g_state.find(((ArmyOrder *)this)->target, 0);
    if (t == 0 || ((Q *)t)->dead() || !((Q *)a)->p506110(t)) {
        ((ArmyUnit *)this)->army_end_order_and_hold_here(a);
        return;
    }
    int cur = ((ArmyOrder *)this)->dest;
    if (cur == -1) {
        lom_cst(8, &(((ArmyOrder *)this)->dest),  (lom_cld(8, &(t->location))));
        lom_cst(8, &(a->flags),  (a->flags | 2));
        if (g_state.army_cmd_attack_msg_404e60_2(a->id, ((ArmyOrder *)this)->dest) != 0)
            return;
        lom_cst(8, &(a->flags),  (a->flags & 0xfffffffd));
        ((Qs *)&g_state)->f404f90(a, t);
        return;
    }
    if (cur != t->location) {
        if (g_state.map.chebyshev(a->location, cur) > 2) {
            lom_cst(8, &(((ArmyOrder *)this)->dest),  (-1));
            ((ArmyUnit *)this)->army_attack_target_if_in_range(a);
            return;
        }
        ((Qs *)&g_state)->f404f90(a, t);
    }
    ((ArmyUnit *)this)->army_attack_target_if_in_range(a);
}
