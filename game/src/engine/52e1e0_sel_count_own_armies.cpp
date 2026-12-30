#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
int G12Z6::sel_count_own_armies()
{
    int n = 0;
    int i;
    for (i = 0; i < 0x1e; i++) {
        G12Un48 *u = (G12Un48 *)((G12Q2 *)&g_5aa12c)->f485080(*(int *)((char *)this + 0x18 + i * 12), 0x2f);
        if (u != 0 && u->f48 == f00)
            n++;
    }
    return n;
}
