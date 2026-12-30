#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/army_unit.h"
struct ArmyH : ArmyA {
    void army_helper_401120();
};
void ArmyH::army_helper_401120()
{
    if (PF(this, int, 2200) == 4) {
        if (this->f68 == 6)
            ((ArmyUnit *)((char *)this + (200)))->Self_go_404830(this);
        else
            ((ArmyUnit *)((char *)this + (200)))->army_helper_404d00(this);
    } else
        ((ArmyUnit *)((char *)this + (200)))->Self_go_404830(this);
    this->f64 = ((ArmyUnit *)this)->army_slot0_420470();
}
