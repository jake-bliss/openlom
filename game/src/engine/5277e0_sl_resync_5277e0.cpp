#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
int G12Sl::f5277e0()
{
    f48 = -1;
    flags |= 8;
    int *e = g_5cd18c.polymorph_table_find(f20);
    if (e == 0)
        return 0;
    return f5274b0(e[1]);
}
