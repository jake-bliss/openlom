#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/army_unit.h"
#include "../../include/lom/uslot.h"
#include "../../include/lom/types/c_g12sl.h"
struct ArmyH : ArmyA {
    int army_tu_4154e0(int kind, int apply);
};
int ArmyH::army_tu_4154e0(int kind, int apply)
{LOM_UNSHIFTED("src/eng/4154e0_army_tu_4154e0.cpp: view unknown step: V:__ZN5ArmyH14army_tu_4154e0Eii:p:52533@src/eng/4154e0_army_tu_4154e0.cpp + 0x0 as A:__ZN5G12Sl7f529140Ev:t");
    int bestA = -1;
    int want = -1;
    int idxA = -1;
    int bestB = -1;
    int idxB = -1;
    switch (kind) {
    case 9:
        want = 0;
        break;
    case 10:
        want = 1;
        break;
    case 0xc:
        want = 2;
        break;
    }
    int i = 0;
    if (this->unit_count > 0) {
        char *p = (char *)this + (408);
        do {
            int k = ((G12Sl *)LOM_UBACK(p, 0x10, (p - 0x10)))->f525fc0();
            if (k >= 0) {
                if (want >= 0 && k == want && (*(int *)p >> 8) > bestA) {
                    bestA = *(int *)p >> 8;
                    idxA = i;
                }
                if ((*(int *)p >> 8) > bestB) {
                    bestB = *(int *)p >> 8;
                    idxB = i;
                }
            }
            i++;
            p += (120);
        } while (i < this->unit_count);
    }
    if (apply != 0 && want >= 0) {
        if (idxA > 0)
            ((ArmyUnit *)this)->army_swap_commander_groups(0, idxA);
        else if (idxB > 0)
            ((ArmyUnit *)this)->army_swap_commander_groups(0, idxB);
    }
    return idxA;
}
