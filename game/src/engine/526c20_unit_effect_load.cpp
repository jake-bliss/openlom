#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
int G12Ob::unit_effect_load(void *fp)
{
    if (f5397f0(this, 4, 1, fp) != 1)
        return 0;
    if (f5397f0((char *)this + 4, 4, 1, fp) != 1)
        return 0;
    if (f5397f0((char *)this + 0xc, 4, 1, fp) != 1)
        return 0;
    if (f5397f0((char *)this + 0x10, 4, 1, fp) != 1)
        return 0;
    if (*(int *)&g_5aa12c >= 0x43) {
        if (f5397f0((char *)this + 0x14, 4, 1, fp) != 1)
            return 0;
        if (f5397f0((char *)this + 0x18, 4, 1, fp) != 1)
            return 0;
    }
    if (*(int *)&g_5aa12c >= 0x51) {
        if (f5397f0((char *)this + 8, 4, 1, fp) != 1)
            return 0;
    }
    return 1;
}
