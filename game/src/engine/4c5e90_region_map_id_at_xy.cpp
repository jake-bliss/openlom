#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
unsigned G9Tm::region_map_id_at_xy(int a, int b)
{
    int i = g_5ae958.f4a51c0(a, b);
    return region_map_id_at_cell(i);
}
