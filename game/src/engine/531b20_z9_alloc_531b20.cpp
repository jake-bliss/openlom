#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
#include "../../include/lom/lp64.h"
struct D2Nd {
    int a;
    D2Nd *next;
};
struct D2Z9 {
    lom_iptr f00;
    lom_iptr f04;
    int f08;
    char lom_gap_0[4]; char p0c[0xc];
    char lom_gap_1[12]; lom_iptr f18; lom_iptr  f1c;
    int z9_alloc(int n);
};
int D2Z9::z9_alloc(int n)
{
    lom_iptr h = f18;
    if (h != 0) {
        D2Nd *last = LOM_I2P(D2Nd *, h);
        while (last->next != 0)
            last = last->next;
        last->next = LOM_I2P(D2Nd *, f1c);
        f1c = h;
    }
    f08 = 0;
    f18 = 0;
    if (f00 != 0)
        eng_dbg_free(LOM_I2P(void *, f00), eng_dbg_file, 0x3f6, 0);
    f00 = LOM_P2I(eng_dbg_alloc(n * 4, eng_dbg_file, 0x3fa, 0));
    if (f00 == 0)
        return 0;
    if (f04 != 0)
        eng_dbg_free(LOM_I2P(void *, f04), eng_dbg_file, 0x3f6, 0);
    f04 = LOM_P2I(eng_dbg_alloc(n * 4, eng_dbg_file, 0x3fa, 0));
    if (f04 == 0) {
        ((G12Z9 *)this)->map_pathfinder_free();
        return 0;
    }
    f08 = n;
    return 1;
}
