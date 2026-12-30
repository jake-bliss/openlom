#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/army_unit.h"
struct ArmyH : ArmyA {
    void army_helper_401100();
};
void ArmyH::army_helper_401100()
{
    if (!((ArmyUnit *)this)->f407d50())
        ((ArmyUnit *)((char *)this + (200)))->army_dispatch_order(this);
}
