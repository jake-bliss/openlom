#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
int G12Z5::sel_get_current_unit_mask()
{
    int i = 0;
    int *p = (int *)((char *)this + 0x18);
    for (; i < 0x1e; i++, p += 3) {
        if (((G12Q *)&g_5aa12c)->f485080(*p, 0x2f) != 0)
            return *(int *)((char *)this + 0x1c + i * 0xc);
    }
    return 0;
}
