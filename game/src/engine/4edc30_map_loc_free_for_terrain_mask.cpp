#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
int G9Ct::map_loc_free_for_terrain_mask(int a, unsigned m)
{
    unsigned u = f4a4c50(a);
    if ((m & u) != 0) {
        if (map_loc_occupied_by_army(a) == 0) {
            if (pl[a].a == 0)
                return 1;
            if ((pl[a].fl & 0xa00000) == 0) {
                G9Ey *e = f4a8330(a, 1);
                if (e != 0 && (e->f30 & 0x40) != 0)
                    return 1;
            } else {
                return 1;
            }
        }
    }
    return 0;
}
