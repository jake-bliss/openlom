#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
unsigned G12Sl::unit_can_cast_breath()
{
    if (f521e00() == 0)
        return 0;
    return flags & 0x400000;
}
