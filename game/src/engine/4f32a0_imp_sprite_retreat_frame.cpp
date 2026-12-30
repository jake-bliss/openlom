#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/containers.h"
#include "../../include/lom/lp64.h"
extern float float_zero_angle;
int G10Ob::imp_sprite_retreat_frame(float a)
{
    float f = a + G2C(float, 96);
    int r = 0;
    if (f < float_zero_angle)
        r = 1;
    G2C(float, 96) = f;
    return r;
}
