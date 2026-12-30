#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
#include "../../include/lom/lp64.h"
void G6Pl::surface_clear_fields()
{
    a0 = 0;
    z18 = 0;
    LOM_X10SET(*this, 0);
    lom_cst(8, &(w),  (0));
    lom_cst(8, &(h),  (0));
    lom_cst(8, &(pitch),  (0));
    lom_cst(8, &(flags),  (0));
    z1c = 0;
}
