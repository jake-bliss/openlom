#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/containers.h"
#include "../../include/lom/lp64.h"
void G10Ob::f4f31f0(lom_iptr a, unsigned short b, int c, unsigned short d)
{
#ifdef __LP64__
    { volatile unsigned short bv = b; b = bv; }
    { volatile unsigned short dv = d; d = dv; }
#endif
    if (a != 0) {
        G2C(lom_iptr, 64) = a;
        imp_sprite_set_sequence(b, c, d);
        f4f3130();
    }
}
