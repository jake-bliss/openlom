#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
void G12Sl::unit_set_special_effect(int i, int on)
{LOM_UNSHIFTED("src/vm/52a710_op_getunittypeeffectivedata.cpp: view unknown step: T:A6@src/eng/41a7d0_army_vslot6_41a7d0.cpp + 0x0 as A:__ZN5G12Sl23unit_set_special_effectEii:t");
    if (on != 0) {
        if (i >= 0 && i <= 7)
            flags |= 1 << (i + 0x18);
    } else if (i >= 0 && i <= 7)
        flags &= ~(1 << (i + 0x18));
}
