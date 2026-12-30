#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
#include "../../include/lom/lp64.h"
void G12Z6::sel_order_move_to(int v)
{
    int cnt = sel_count_own_armies();
    if (cnt > 0) {
        int n = 0x1e;
        int *p = (int *)((char *)this + 0x18);
        do {
            G12Un48 *u = (G12Un48 *)((G12Cb *)&g_5aa12c)->f482ac0(*p, 0);
            if (u != 0 && u->f48 == f00) {
                ((G12Cb *)&g_5aa12c)->f404f60(LOM_P2I(u), v);
            }
            p += 3;
            n--;
        } while (n != 0);
    }
}
