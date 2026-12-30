#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct Q {
    int a(int, int) __asm__("__lom_abi_af2c2996b6");
};
struct Self : ArmyA {
    int army_total_value();
};
int Self::army_total_value()
{
    int i, sum = 0;
    for (i = 0; i < unit_count; i++)
        sum += ((Q *)&slots[i])->a(id, i);
    return sum;
}
