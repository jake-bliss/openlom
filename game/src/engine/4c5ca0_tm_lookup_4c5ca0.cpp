#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
unsigned G9Tm::f4c5ca0(int a, int b)
{
    int i = ((G9Ct *)&g_5ae958)->f4a6180(a, b);
    G9Ce *t = map_cells;
    if (i != -1 && t[i].b < g_5ae9a4)
        return region_map_id_at_cell(i);
    return g_5af0d8;
}
