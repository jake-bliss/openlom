#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap16146.h"

#include "../../include/lom/game/core/pools.h"
int G12Z3::f52bf50()
{
    G12Rr *r = ((G12Sb *)((char *)this + (384)))->f521e00();
    if (r != 0) {
        int v = r->f164;
        if (v >= 0 && v < 0x23)
            return g_574320[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5718816 + lom_ix(v) * 4) - 5747424) / 4)];
    }
    return -1;
}
