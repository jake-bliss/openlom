#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/game/interface/selection.h"
unsigned G2BSel::f437680(G2BSelArmy *a)
{
    unsigned mask = 0;
    int want = -1;
    if (a->f416a30() && !(flags & 0x2100))
        return 0;
    if (flags & 0x40000) {
        G2BSelEnt *e = g_5aa12c.f482ac0(owner, 2);
        if (!e)
            want = -1;
        else
            want = e->f56;
    }
    for (int i = 0; i < a->n; i++) {
        unsigned bit = 1 << i;
        if (!(flags & 0x100)) {
            if (a->slots[i].unit_is_leader())
                bit = 0;
        }
        if (want >= 0) {
            if (!a->slots[i].f529180() || a->slots[i].f4e8bc0() != want)
                bit = 0;
        }
        mask |= bit;
    }
    return mask;
}
