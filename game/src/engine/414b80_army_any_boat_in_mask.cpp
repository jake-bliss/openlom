#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/army_unit.h"
struct ArmyH : ArmyA {
    int army_any_boat_in_mask(unsigned mask);
};
int ArmyH::army_any_boat_in_mask(unsigned mask)
{
    for (int i = 0; i < unit_count; i++) {
        if (mask & (1 << i)) {
            if (((ArmySlots *)&slots[i])->f415470())
                return 1;
        }
    }
    return 0;
}
