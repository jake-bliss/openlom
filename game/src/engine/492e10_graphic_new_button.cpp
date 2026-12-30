#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/containers_imports.h"
#include "../../include/lom/lp64.h"
int G6ImpArr::graphic_new_button(int a)
{
    int r = graphic_find_free_slot();
    G6Imp *s = graphic_slot_at(r);
    if (s == 0) {
        r = -1;
    } else {
        void *k = graphic_get_button_frame(a);
        if (k == 0) {
            r = -1;
        } else {
            G6Pl3 *q = new G6Pl3(LOM_P2I(k), 0, 0, 0);
            s->p = q;
            if (q == 0)
                r = -1;
            else
                lom_cst(8, &(s->kind),  (3));
        }
    }
    return r;
}
