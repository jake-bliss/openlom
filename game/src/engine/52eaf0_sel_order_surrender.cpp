#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
void G12Z6::sel_order_surrender()
{
    int i;
    for (i = 0; i < 0x1e; i++) {
        G12Un48 *u = (G12Un48 *)((G12Cb *)&g_5aa12c)->f482ac0(*(int *)((char *)this + 0x18 + i * 12), 0);
        if (u != 0 && u->f48 == f00)
            ((G12Cb *)&g_5aa12c)->f4078c0(u->f28);
    }
}
