#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
int G6ImpArr::graphic_new_xywh(int l, int t, int r, int b)
{
    int i = graphic_find_free_slot();
    G6Imp *s = graphic_slot_at(i);
    if (s == 0)
        return -1;
    G6Pl6 *q = new G6Pl6(l, t, r, b);
    s->p = q;
    if (q == 0)
        return -1;
    lom_cst(8, &(s->kind),  (6));
    return i;
}
