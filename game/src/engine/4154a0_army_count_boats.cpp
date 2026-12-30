#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/army_unit.h"
struct ArmyH : ArmyA {
    int army_count_boats();
};
int ArmyH::army_count_boats()
{
    int n = 0;
    for (int i = 0; i < unit_count; i++) {
        if (((ArmySlots *)&slots[i])->f415470())
            n++;
    }
    return n;
}
