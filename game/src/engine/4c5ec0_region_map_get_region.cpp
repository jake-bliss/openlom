#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
G9Sc *G9Tm::region_map_get_region(int i)
{
    if (i >= 0 && i < cnt)
        return &arr[i];
    return (G9Sc *)&dflt;
}
