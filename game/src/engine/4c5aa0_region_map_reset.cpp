#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
#include "../../include/lom/direct.h"
void G9Tm::region_map_reset()
{
    EnterCriticalSection(cs);
    a0 = 0;
    a8 = 0;
    a4 = 0;
    ac = 0;
    arr = 0;
    cnt = 0;
    f1b4 = 0;
    dflt.map_region_set_name(g_579274);
    f1b8 = 0;
    LeaveCriticalSection(cs);
}
