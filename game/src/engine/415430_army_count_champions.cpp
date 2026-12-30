#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/c_g12sl.h"
struct ArmyH : ArmyA {
    int army_count_champions();
};
int ArmyH::army_count_champions()
{
    int n = 0;
    for (int i = 0; i < unit_count; i++) {
        if (((G12Sl *)&slots[i])->f525fc0() >= 0)
            n++;
    }
    return n;
}
