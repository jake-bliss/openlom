#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
int G12Sl::unit_figure_count()
{
    G12Un *u = unit_get_figure_group();
    if (u == 0)
        return 1;
    return u->count;
}
