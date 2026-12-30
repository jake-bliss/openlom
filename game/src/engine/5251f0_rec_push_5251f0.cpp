#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap26.h"

#include "../../include/lom/game/core/pools.h"
int G12Rec::f5251f0(int v)
{
    if (9 < G2C(int, 988))
        return 0;
    (*(int *)((char *)this + (lom_cm(lom_offmap26_v, lom_offmap26_s, 26, 0 + lom_ix((0x350 + (*(int *)((char *)this + (988))) * 4))) - 0))) = (LOM_UNSHIFTED("src/eng/5251f0_rec_push_5251f0.cpp:6: st: integer of unknown width: some slots here are pointers"), v);
    G2C(int, 988)++;
    return 1;
}
