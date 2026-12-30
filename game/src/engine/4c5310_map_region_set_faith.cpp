#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
void G9Ob::map_region_set_faith(int i, int v)
{
    int m = 1 << i;
    if (v != 0)
        c9 |= m;
    else
        c9 &= ~m;
}
