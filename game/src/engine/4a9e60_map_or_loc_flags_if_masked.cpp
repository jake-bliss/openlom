#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
#include "../../include/lom/lp64.h"
void G7Map::map_or_loc_flags_if_masked(unsigned a, unsigned b)
{
    int i = 0;
    if (0 < loc_count) {
        do {
            unsigned *p = LOM_LOCP(locs, i);
            unsigned f = *p;
            if ((f & a) != 0)
                *p = b | f;
            i++;
        } while (i < loc_count);
    }
}
