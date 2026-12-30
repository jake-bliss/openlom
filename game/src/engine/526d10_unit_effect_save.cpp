#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
int G12Ob::unit_effect_save(void *fp)
{
    if (f539660(this, 4, 1, fp) != 1)
        return 0;
    if (f539660((char *)this + 4, 4, 1, fp) != 1)
        return 0;
    if (f539660((char *)this + 0xc, 4, 1, fp) != 1)
        return 0;
    if (f539660((char *)this + 0x10, 4, 1, fp) != 1)
        return 0;
    if (f539660((char *)this + 0x14, 4, 1, fp) != 1)
        return 0;
    if (f539660((char *)this + 0x18, 4, 1, fp) != 1)
        return 0;
    return f539660((char *)this + 8, 4, 1, fp) == 1;
}
