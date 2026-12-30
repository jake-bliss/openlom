#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/c_g12sl.h"
struct Self : ArmyA {
    int army_average_health_percent();
};
int Self::army_average_health_percent()
{
    int i, sum;
    if (!unit_count)
        return 0;
    sum = 0;
    for (i = 0; i < unit_count; i++)
        sum += ((G12Sl *)&slots[i])->unit_health_percent();
    return sum / unit_count;
}
