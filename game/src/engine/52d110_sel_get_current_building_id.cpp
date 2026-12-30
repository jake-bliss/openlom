#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
int G12Z4::sel_get_current_building_id()
{
    int i;
    for (i = 0; i < 0x1e; i++) {
        G12Ct *c = (G12Ct *)((G12Q3 *)&g_5aa12c)->f482ac0(*(int *)((char *)this + 0x18 + i * 12), 2);
        if (c != 0)
            return c->f28;
    }
    return -1;
}
