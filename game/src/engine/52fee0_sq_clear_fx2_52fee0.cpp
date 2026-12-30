#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap20.h"

#include "../../include/lom/game/core/pools.h"
#include "../../include/lom/uslot.h"
struct D2Zf2 : G12Z7 {
    void sq_clear_fx2();
};
extern G12C4 spell_table;
void D2Zf2::sq_clear_fx2()
{LOM_UNSHIFTED("src/eng/52fee0_sq_clear_fx2_52fee0.cpp: view unknown step: V:__ZN5D2Zf212sq_clear_fx2Ev:u:98569@src/eng/52fee0_sq_clear_fx2_52fee0.cpp + 0x0 as A:__ZN5G12Sl7f529140Ev:t");
    int *u = sel_find_current_army();
    if (u != 0 && u[(36)] == f00) {
        int k = f52c8a0();
        if (k >= 0) {
#ifdef __LP64__
            G12Cl *c = ((G12Sl *)USLOT(u, k))->f529180();
#else
            G12Cl *c = ((G12Sl *)(u + k * 0x13 + 0x31))->f529180();
#endif
            if (c != 0) {
                G12Rx *r = (G12Rx *)spell_table.f4efe80(c->f1c);
                if (r != 0)
                    r->f4efeb0();
            }
        }
    }
}
