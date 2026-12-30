#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap20.h"

#include "../../include/lom/game/core/pools.h"
#include "../../include/lom/uslot.h"
void G12Z7::sel_use_right_artifact()
{LOM_UNSHIFTED("src/eng/52fd60_sel_use_right_artifact.cpp: view unknown step: V:__ZN5G12Z722sel_use_right_artifactEv:p:98470@src/eng/52fd60_sel_use_right_artifact.cpp + 0x0 as T:G1DS12@src/eng/428c10_art_list_find_left_hand.cpp");
    int *p = sel_find_current_army();
    if (p != 0 && p[(36)] == f00) {
        int i = f52c8a0();
        if (i >= 0) {
            G12Ar2 *a = ((G12Sl *)(USLOT(p, i)))->f428c40();
            if (a != 0) {
                if (a->art_unit_can_use_spell(p[(20)], i, 1) != 0)
                    a->f42c300(p[(20)], i);
            }
        }
    }
}
