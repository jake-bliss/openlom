#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
char *G9Ob::map_region_get_name()
{
    char *r = s;
    if (r == 0)
        r = g_579274;
    return r;
}
