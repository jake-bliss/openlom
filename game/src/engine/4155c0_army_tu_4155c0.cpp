#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/c_g11id.h"
struct ArmyH : ArmyA {
    int army_tu_4155c0();
};
int ArmyH::army_tu_4155c0()
{
    for (int i = 0; i < unit_count; i++) {
        if (!((G11Id *)&slots[i])->unit_type_can_combine())
            return 0;
    }
    return 1;
}
