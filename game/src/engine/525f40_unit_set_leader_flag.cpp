#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
int G12Sl::unit_set_leader_flag(int v)
{
    if (def == 0)
        return 0;
    if (v)
        def->f8 |= 1;
    else
        def->f8 &= ~1u;
    return 1;
}
