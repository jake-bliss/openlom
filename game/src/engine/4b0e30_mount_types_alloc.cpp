#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine_clusters.h"
#ifdef __LP64__
#endif
int G7Fr8::mount_types_alloc(int n)
{
    int r;
    if (n < 1)
        r = 0;
    else {
        f4b0e00();
        G7S12 *p = new G7S12[n];
        p8 = (int *)p;
        r = 0;
        if (p != 0) {
            p0 = n;
            p4 = 0;
            r = 1;
#ifdef __LP64__
#endif
        }
    }
    return r;
}
