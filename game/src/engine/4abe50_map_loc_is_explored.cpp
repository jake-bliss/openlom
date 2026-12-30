#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
#include "../../include/lom/lp64.h"
int G7Map::map_loc_is_explored(int i, int b)
{
    int m = 1 << b;
    return ((unsigned char)*LOM_LOCP(locs, i) & (unsigned char)m) != 0;
}
