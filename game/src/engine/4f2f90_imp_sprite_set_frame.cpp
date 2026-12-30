#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/containers.h"
#include "../../include/lom/lp64.h"
void G10Ob::imp_sprite_set_frame(unsigned a, unsigned short b)
{
    if (G2C(lom_iptr, 80) != 0) {
        f4f2f70(a);
        G2C(float, 96) = (float)b;
    }
}
