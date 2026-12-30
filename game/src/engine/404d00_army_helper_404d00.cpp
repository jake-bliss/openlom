#include "../../include/lom/unit.h"
#include "../../include/lom/types/army_order.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/army_unit.h"
struct ArmyH : ArmyA {
    void army_helper_404d00(Entity *a);
};
void ArmyH::army_helper_404d00(Entity *a)
{
    Entity *e = g_state.find(((ArmyOrder *)this)->f0c, 0);
    if (e != 0) {
        ((ArmyUnit *)a)->missile_fire_from_unit(e);
        if (g_state.f47c9e0_call(e->owner))
            ((ArmyUnit *)((char *)e + (200)))->army_react_404ae0(a, e);
    }
}
