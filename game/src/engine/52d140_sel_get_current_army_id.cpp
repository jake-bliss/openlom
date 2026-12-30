#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
int G12Z::sel_get_current_army_id()
{
    int *p = sel_find_current_army();
    if (p == 0)
        return -1;
    return p[(20)];
}
