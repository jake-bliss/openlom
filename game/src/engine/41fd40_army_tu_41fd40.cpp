#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/c_g12sl.h"
struct Self : ArmyA {
    int army_tu_41fd40();
};
int Self::army_tu_41fd40()
{
    int i, min = 999, out;
    for (i = 0; i < unit_count; i++) {
        ((G12Sl *)&slots[i])->unit_get_attr_total(0x2e, &out);
        if (min >= out)
            min = out;
    }
    return min != 999 ? min : 0;
}
