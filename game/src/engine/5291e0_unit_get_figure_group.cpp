#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
G12Un *G12Sl::unit_get_figure_group()
{
    G12Def *d = def;
    if (d == 0)
        return 0;
    return d->f4 == 3 ? (G12Un *)d : 0;
}
