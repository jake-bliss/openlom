#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
#include "../../include/lom/lp64.h"
void G7Map::map_set_loc_explored(int i, int b, int on)
{
    unsigned m = 1 << b;
    int t = on;
    m &= 0xff;
    unsigned *p = LOM_LOCP(locs, i);
    if (t != 0) {
        *p = *p | m;
        return;
    }
    *p = *p & ~m;
}
