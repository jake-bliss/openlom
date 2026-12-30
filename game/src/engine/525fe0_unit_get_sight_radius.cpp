#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
int G12Sl::unit_get_sight_radius()
{
    int r = 5;
    unit_get_attr_total(0x31, &r);
    return r;
}
