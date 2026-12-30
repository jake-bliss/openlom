#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
int *G12Z::sel_find_current_army()
{
    int i = 0;
    int *p = (int *)((char *)this + 0x18);
    for (; i < 0x1e; i++, p += 3) {
        G12Un48 *a = ((G12Cb *)&g_5aa12c)->f485080(*p, 0x2f);
        if (a != 0) {
            if (a->f420580() == 0 || (~a->f30 & 0x100) != 0)
                return (int *)a;
            *p = -1;
        }
    }
    return 0;
}
