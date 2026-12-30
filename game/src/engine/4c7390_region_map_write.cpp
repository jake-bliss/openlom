#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
#include "../../include/lom/direct.h"
int G9Tm::region_map_write(void *fp)
{
    EnterCriticalSection(cs);
    f539660(&a4, 4, 1, fp);
    f539660(&a8, 4, 1, fp);
    if (ac != 0)
        f539660(a0, ac * 6, 1, fp);
    f539660(&cnt, 4, 1, fp);
    int n = cnt;
    if (n != 0) {
        int i = 0;
        if (0 < n) {
            do {
                ((G9Ob *)&arr[i])->map_region_write(fp);
                i++;
            } while (i < cnt);
        }
    }
    dflt.map_region_write(fp);
    LeaveCriticalSection(cs);
    return 1;
}
