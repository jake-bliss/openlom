#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
int G12Sl::unit_get_original_type()
{
    int *e = g_5cd18c.polymorph_table_find(f20);
    if (e == 0)
        return f00;
    return e[1];
}
