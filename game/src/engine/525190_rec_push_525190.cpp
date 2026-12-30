#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap26.h"

#include "../../include/lom/game/core/pools.h"
int G12Rec::f525190(int v)
{
    if (9 < G2C(int, 900))
        return 0;
    (*(int *)((char *)this + (lom_cm(lom_offmap26_v, lom_offmap26_s, 26, 0 + lom_ix((0x2f8 + (*(int *)((char *)this + (900))) * 4))) - 0))) = (LOM_UNSHIFTED("src/eng/525190_rec_push_525190.cpp:6: st: integer of unknown width: some slots here are pointers"), v);
    G2C(int, 900)++;
    return 1;
}
