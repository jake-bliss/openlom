#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/containers.h"
#include "../../include/lom/lp64.h"
int G10Ob::imp_sprite_advance_frame(float a)
{
    float f = a + G2C(float, 96);
    G2C(float, 96) = f;
    int r = 0;
    if (f >= (float)*(unsigned short *)(G2C(lom_iptr, 88) + 2))
        r = 1;
    return r;
}
