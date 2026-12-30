#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
int G9Ob::map_region_has_race(int i)
{
    return (c8 & (1 << i)) != 0;
}
