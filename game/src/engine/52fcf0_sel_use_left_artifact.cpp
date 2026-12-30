#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap21.h"

#include "../../include/lom/game/core/pools.h"
#include "../../include/lom/uslot.h"
void G12Z7::sel_use_left_artifact()
{LOM_UNSHIFTED("src/eng/52fcf0_sel_use_left_artifact.cpp: view unknown step: V:__ZN5G12Z721sel_use_left_artifactEv:p:98470@src/eng/52fcf0_sel_use_left_artifact.cpp + 0x0 as T:G1DS12@src/eng/428c10_art_list_find_left_hand.cpp");
    int *p = sel_find_current_army();
    if (p != 0 && p[(36)] == f00) {
        int i = f52c8a0();
        G12Ar2 *a;
        if (i < 0) {
            if (p[(38)] != 1)
                return;
            i = 0;
        }
        a = ((G12Sl *)(USLOT(p, i)))->f428c10();
        if (a != 0 && a->art_unit_can_use_spell(p[(20)], i, 1) != 0)
            a->f42c300(p[(20)], i);
    }
}
