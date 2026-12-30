#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/containers_imports.h"
int G6ImpArr::graphic_new_crop(int a, G6R r)
{
    int i = graphic_find_free_slot();
    G6Imp *s = graphic_slot_at(i);
    if (s != 0) {
        G6Pr *q = new G6Pr(a, r);
        s->p = q;
        if (q != 0) {
            lom_cst(8, &(s->kind),  (15));
            return i;
        }
    }
    return -1;
}
