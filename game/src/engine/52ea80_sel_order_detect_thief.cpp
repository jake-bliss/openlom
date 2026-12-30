#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
void G12Z6::sel_order_detect_thief()
{
    int n = 0x1e;
    int *p = (int *)((char *)this + 0x18);
    do {
        G12Un48 *u = (G12Un48 *)((G12Cb *)&g_5aa12c)->f482ac0(*p, 0);
        if (u == 0) {
        L1:
            u = ((G12Cb *)&g_5aa12c)->f485080(*p, 0x2f);
            if (u != 0 && u->f48 == f00 && (u->f30 & 0x40000000) != 0) {
            L2:
                ((G12Cb *)&g_5aa12c)->f507260(u->f28);
            }
        } else {
            if (u->f48 == f00)
                goto L2;
            if (u == 0)
                goto L1;
        }
        p += 3;
        n--;
    } while (n != 0);
}
