#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
int G12Eff::unit_effect_merge(G12Eff *l)
{
    if (l == 0)
        return 0;
    while (l->f00 != f00 || l->f0c != f0c || l->f10 != f10 || l->f14 != f14 || l->f08 != f08) {
        l = l->next;
        if (l == 0)
            return (int)l;
    }
    l->f04 += f04;
    l->f18 = f18;
    return 1;
}
