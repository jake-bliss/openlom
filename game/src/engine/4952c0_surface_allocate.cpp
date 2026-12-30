#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
#include "../../include/lom/lp64.h"
int G6Pl::surface_allocate(int w_, int h_, int flag)
{
    surface_free();
    if (w_ < 1 || h_ < 1)
        return 0;
    lom_cst(8, &(w),  (w_));
    lom_cst(8, &(h),  (h_));
    lom_cst(8, &(pitch),  (w_ + (w_ & 1)));
    if (flag != 0)
        pitch *= 2;
    a0 = LOM_P2I(eng_dbg_alloc(pitch * h, eng_dbg_file, 0x3fa, 0));
    if (a0 == 0) {
        lom_cst(8, &(pitch),  (0));
        lom_cst(8, &(h),  (0));
        lom_cst(8, &(w),  (0));
        return 0;
    }
    surface_memory_bytes += pitch * h;
    if (flag != 0) {
        lom_cst(8, &(flags),  (5));
        return 1;
    }
    lom_cst(8, &(flags),  (3));
    return 1;
}
