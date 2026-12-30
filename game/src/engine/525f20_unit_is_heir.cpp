#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
unsigned G12Sl::unit_is_heir()
{
    if (def == 0)
        return 0;
    return (def->f8 >> 1) & 1;
}
