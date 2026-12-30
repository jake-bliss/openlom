#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/army_order.h"
struct Q {
    void a(int) __asm__("__ZN5Ent4114army_set_stateEi");
};
struct ArmyH : ArmyA {
    void army_end_order_and_hold_here(Entity *a);
};
void ArmyH::army_end_order_and_hold_here(Entity *a)
{
    int l = a->location;
    lom_cst(8, &(((ArmyOrder *)this)->kind),  (1));
    lom_cst(8, &(((ArmyOrder *)this)->dest),  (l));
    ((Q *)a)->a(2);
}
