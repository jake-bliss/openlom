#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
int G12Sl::unit_get_special_effect(int i)
{
    if (i >= 0 && i <= 7 && (flags & (1 << (i + 0x18))) != 0)
        return 1;
    return 0;
}
