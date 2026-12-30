#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
#include "../../include/lom/lp64.h"
int G6ImpArr::graphic_new_doodad(int a, int b, int c, int d, int e)
{
    int r = graphic_find_free_slot();
    G6Imp *s = graphic_slot_at(r);
    if (s != 0) {
        lom_iptr k = graphic_get_page(a);
        if (k != 0) {
            G6Pl4 t((G6Pl *)k, b, c, d, e);
            if (t.doodad_is_valid() != 0) {
                G6Pl4 *q = new G6Pl4((G6Pl *)k, b, c, d, e);
                s->p = q;
                if (q != 0) {
                    lom_cst(8, &(s->kind),  (4));
                    return r;
                }
            }
        }
    }
    return -1;
}
