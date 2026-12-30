#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
int G6Sc::crop_rect(int *r, int px, int py)
{
    G6Imp *s = imp_table.graphic_slot_at(id);
    if (s == 0)
        return 0;
    r[0] = x + px;
    r[1] = y + py;
    r[2] = w + px + x - 1;
    r[3] = h + py + y - 1;
    return 1;
}
