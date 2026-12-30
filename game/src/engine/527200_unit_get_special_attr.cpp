#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
int G12Sl::unit_get_special_attr(int k, int *o)
{
    switch (k) {
    case 0x96:
        *o = lom_cld(8, &(f00));
        return 1;
    case 0x97:
        *o = unit_health_percent();
        return 1;
    case 0x98:
        *o = f04;
        return 1;
    case 0x99:
        *o = f0c;
        return 1;
    default:
        return 0;
    case 0x9b:
        *o = f525fc0();
        return 1;
    case 0x9d:
        break;
    case 0x9e:
        *o = lom_cld(8, &(f20));
        return 1;
    case 0x9f: {
        G12Cl *d = f529180();
        if (d == 0)
            return 0;
        *o = lom_cld(8, &(d->f14));
        return 1;
    }
    case 0xa0:
        *o = lom_cld(8, &(flags));
        return 1;
    }
    if (f529140() == 0) {
        *o = -1;
        return 1;
    }
    *o = lom_cld(8, &(def->f10));
    return 1;
}
