#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
G12Ob *G12Ob::unit_effect_ctor()
{
    g_5d3808 += 0x20;
    G2C(int, 0x18) = 0;
    G2C(int, 8) = 0;
    lom_cst(8, &((*(int *)((char *)this + (32)))),  (0));
    return this;
}
