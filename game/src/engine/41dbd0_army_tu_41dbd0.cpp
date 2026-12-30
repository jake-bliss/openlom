#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/c_g1dimp.h"
struct Self {
    void army_tu_41dbd0(int a, int b, int c);
};
void Self::army_tu_41dbd0(int a, int b, int c)
{
    G1DImp *q = (G1DImp *)&PF(this, char, 2248);
    q->fx_set_init(a, 0, -1);
    lom_cst(8, &(PF(q, int, 0)),  (b));
    if (c >= 0)
        lom_cst(8, &(PF(this, int, 2256)),  (c));
}
