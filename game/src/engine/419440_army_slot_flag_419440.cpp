#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct ArmyS : ArmyA {
    int army_slot_flag_419440();
};
int ArmyS::army_slot_flag_419440()
{
    return slots[f50].w[(16)] & 2;
}
