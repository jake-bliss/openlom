#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
#include "../../include/lom/lp64.h"
int G6Pl::surface_set_sub_rect(G6Pl *src, int *rect)
{
    int l = rect[0];
    int t = rect[1];
    int r = rect[2];
    int b = rect[3];
    if (l < 0) l = 0;
    if (t < 0) t = 0;
    if (r < l) r = l;
    if (b < t) b = t;
    if (r >= src->w) r = src->w - 1;
    if (b >= src->h) b = src->h - 1;
    z18 = 0;
    LOM_X10SET(*this, LOM_X10V(*src));
    lom_cst(8, &(w),  (r - l + 1));
    lom_cst(8, &(h),  (b - t + 1));
    lom_cst(8, &(pitch),  (lom_cld(8, &(src->pitch))));
    lom_cst(8, &(flags),  (src->flags & ~9));
    int m = (flags & 4) ? 2 : 1;
    a0 = t * pitch + m * l + src->a0;
    return 1;
}
