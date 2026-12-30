#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/direct.h"
int G6ImpArr::graphic_new_animation(int a, int b, int c, int d, int e)
{
    int r = graphic_find_free_slot();
    G6Imp *s = graphic_slot_at(r);
    if (s != 0) {
        G6Pl4 *g = graphic_get_doodad(a);
        if (g != 0) {
            G6Pl *gp = g->a;
            int xw = g->d * c + g->b;
            int q2 = ((c - 1 + b) / c) * g->e;
            if (xw > gp->w || g->c + q2 > gp->h) {
                OutputDebugStringA("Animation frames exceed graphic page size\r\n");
            } else {
                G6Pl8 *q = new G6Pl8(LOM_P2I(g), b, c, d, e);
                s->p = q;
                if (q != 0) {
                    lom_cst(8, &(s->kind),  (8));
                    return r;
                }
            }
        }
    }
    return -1;
}
