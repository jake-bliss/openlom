#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
int G6Sd::remap_bounds(int *r, int px, int py)
{
    G6Imp *s = imp_table.graphic_slot_at(id);
    if (s == 0)
        return 0;
    return s->graphic_bounds((G5Rect *)r, px, py);
}
