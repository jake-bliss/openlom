#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
#include "../../include/lom/lp64.h"
int G7Map::map_write_loc_flags(int *fp)
{
    if (fp == 0)
        return 0;
    int *p = &loc_count;
    eng_fwrite(p, 4, 1, fp);
    int i = 0;
    if (0 < *p) {
        do {
            eng_fwrite((char *)LOM_LOCP(locs, i), 4, 1, fp);
            if ((char)i == -1)
                ((GameStateB9 *)&g_state)->f487730(fp);
            i++;
        } while (i < *p);
    }
    return 1;
}
