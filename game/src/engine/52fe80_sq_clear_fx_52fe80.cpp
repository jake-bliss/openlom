#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap20.h"

#include "../../include/lom/game/core/pools.h"
#include "../../include/lom/uslot.h"
struct D2Zf : G12Z7 {
    void sq_clear_fx();
};
extern G12C4 spell_table;
void D2Zf::sq_clear_fx()
{LOM_UNSHIFTED("src/eng/52fe80_sq_clear_fx_52fe80.cpp: view unknown step: V:__ZN4D2Zf11sq_clear_fxEv:u:98561@src/eng/52fe80_sq_clear_fx_52fe80.cpp + 0x0 as A:__ZN5G12Sl7f529140Ev:t");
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
                G12Rx *r = (G12Rx *)spell_table.f4efe80(c->f18);
                if (r != 0)
                    r->f4efeb0();
            }
        }
    }
}
