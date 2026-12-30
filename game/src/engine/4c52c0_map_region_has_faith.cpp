#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
int G9Ob::map_region_has_faith(int i)
{
    return (c9 & (1 << i)) != 0;
}
