#include "../../include/lom/unit.h"
#include "../../include/lom/game/army/turn_lists.h"
int G1CArmyS::army_unit_can_transfer_artifacts(int i)
{
    if (i >= 0 && i < unit_count)
        return ((G1CSlotS *)&slots[i])->f52b210();
    return 0;
}
