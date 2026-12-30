#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
int G7Map::map_loc_index_valid(int i)
{
    if (i >= 0 && i < loc_count)
        return 1;
    return 0;
}
