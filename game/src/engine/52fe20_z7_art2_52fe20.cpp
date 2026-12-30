#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap20.h"

#include "../../include/lom/game/core/pools.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/uslot.h"
extern char spell_table[];
void G12Z7::f52fe20()
{LOM_UNSHIFTED("src/eng/52fe20_z7_art2_52fe20.cpp: view unknown step: V:__ZN5G12Z77f52fe20Ev:p:98495@src/eng/52fe20_z7_art2_52fe20.cpp + 0x0 as A:__ZN5G12Sl7f529140Ev:t");
    int *p = sel_find_current_army();
    if (p != 0 && p[(36)] == f00) {
        int i = f52c8a0();
        if (i >= 0) {
            G12Cl *c = ((G12Sl *)(USLOT(p, i)))->f529180();
            if (c != 0) {
                unsigned *r = ((G12C4 *)&spell_table)->f4efe80(c->f24);
                if (r != 0)
                    ((G12Rx *)r)->f4efeb0();
            }
        }
    }
}
