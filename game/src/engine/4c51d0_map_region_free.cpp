#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
void G9Ob::map_region_free()
{
    if (s != 0) {
        f53385e(s, eng_dbg_file, 0x3f6, 0);
        s = 0;
    }
    map_region_free_neighbor_list();
}
