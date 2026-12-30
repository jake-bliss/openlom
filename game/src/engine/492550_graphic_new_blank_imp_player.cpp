#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
int G6ImpArr::graphic_new_blank_imp_player()
{
    int i = graphic_find_free_slot();
    G6Imp *s = graphic_slot_at(i);
    if (s == 0)
        return -1;
    G6Pq *q = new G6Pq;
    s->p = q;
    if (q == 0)
        return -1;
    lom_cst(8, &(s->kind),  (14));
    return i;
}
