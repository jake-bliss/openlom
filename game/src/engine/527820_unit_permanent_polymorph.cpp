#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
int G12Sl::unit_permanent_polymorph(int nid)
{
    if (f5274b0(nid) != 0) {
        int *e = g_5cd18c.polymorph_table_find(f20);
        if (e != 0)
            e[1] = nid;
        return 1;
    }
    return 0;
}
