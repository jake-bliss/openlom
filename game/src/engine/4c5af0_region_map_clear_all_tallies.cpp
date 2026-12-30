#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
#include "../../include/lom/direct.h"
void G9Tm::region_map_clear_all_tallies()
{
    EnterCriticalSection(cs);
    int i = 0;
    if (cnt > 0) {
        do {
            arr[i].map_region_clear_strengths();
            i++;
        } while (i < cnt);
    }
    LeaveCriticalSection(cs);
}
