#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
void G9Ob::map_region_dtor_thunk()
{
    map_region_free();
}
