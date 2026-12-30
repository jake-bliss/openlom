#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
#include "../../include/lom/lp64.h"
G6Sn::G6Sn(lom_iptr a, lom_iptr b)
{
    a110 = 0;
    a114 = 0;
    a118 = 1;
    g_583718 += 0x124;
    imp_reset();
    f49b450(a, b);
}
