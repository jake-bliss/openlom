#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
void G9Ob::map_region_set_race(int i, int v)
{
    int m = 1 << i;
    if (v != 0)
        c8 |= m;
    else
        c8 &= ~m;
}
