#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
int G6ImpArr::graphic_new_remap(int x, int y)
{
    int i = graphic_find_free_slot();
    G6Imp *s = graphic_slot_at(i);
    if (s == 0)
        return -1;
    G6Pl16 *q = new G6Pl16(x, y);
    s->p = q;
    if (q == 0)
        return -1;
    lom_cst(8, &(s->kind),  (16));
    return i;
}
