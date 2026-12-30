#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/late_classes.h"
void J2Map::map_zero_visibility()
{
    int i = 0;
    while (i < nlocs) {
        locs[i].flags &= 0xffffff00;
        i++;
    }
    int s = local_player_record_index;
    f4a90b0((&g_5a7d90)[s].state);
}
