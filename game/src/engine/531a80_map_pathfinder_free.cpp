#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
#include "../../include/lom/lp64.h"
struct D2Nd {
    int a;
    D2Nd *next;
};
void G12Z9::map_pathfinder_free()
{
    D2Nd *h = LOM_I2P(D2Nd *, f18);
    D2Nd *n;
    if (h != 0) {
        D2Nd *last = h;
        D2Nd *nx;
        for (nx = h->next; nx != 0; nx = nx->next)
            last = nx;
        last->next = LOM_I2P(D2Nd *, f1c);
        f1c = LOM_P2I(h);
    }
    n = LOM_I2P(D2Nd *, f1c);
    f18 = 0;
    while (n != 0) {
        f1c = LOM_P2I(n->next);
        if (n != 0)
            eng_dbg_free(n, eng_dbg_file, 0x3eb, 0);
        n = LOM_I2P(D2Nd *, f1c);
    }
    if (f00 != 0) {
        eng_dbg_free(LOM_I2P(void *, f00), eng_dbg_file, 0x3f6, 0);
        f00 = 0;
    }
    if (f04 != 0) {
        eng_dbg_free(LOM_I2P(void *, f04), eng_dbg_file, 0x3f6, 0);
        f04 = 0;
    }
    f08 = 0;
}
