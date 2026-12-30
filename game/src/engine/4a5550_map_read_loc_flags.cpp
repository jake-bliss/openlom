#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
#include "../../include/lom/lp64.h"
int G7Map::map_read_loc_flags(int *fp)
{
    int n;
    if (fp == 0)
        return 0;
    eng_fread(&n, 4, 1, fp);
    if (n != loc_count)
        return 0;
    int i = 0;
    if (0 < loc_count) {
        do {
            eng_fread((char *)LOM_LOCP(locs, i), 4, 1, fp);
            if ((char)i == -1)
                ((GameStateB9 *)&g_state)->f487730(fp);
            i++;
        } while (i < loc_count);
    }
    return 1;
}
