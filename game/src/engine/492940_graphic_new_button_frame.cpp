#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/containers_imports.h"
int G6ImpArr::graphic_new_button_frame(int a, int b, int c, int d, int e, int f)
{
    int r = graphic_find_free_slot();
    G6Imp *s = graphic_slot_at(r);
    if (s == 0) {
        r = -1;
    } else {
        G6Pl4 *pa = graphic_get_doodad(a);
        if (pa == 0) {
            r = -1;
        } else {
            G6Pl4 *pb = graphic_get_doodad(b);
            if (pb == 0) {
                r = -1;
            } else {
                G6Rc *r0 = (G6Rc *)graphic_get_xywh(c);
                if (r0 == 0) {
                    r = -1;
                } else {
                    G6Rc *r1 = (G6Rc *)graphic_get_xywh(d);
                    if (r1 == 0) {
                        r = -1;
                    } else {
                        G6Rc *r2 = (G6Rc *)graphic_get_xywh(e);
                        if (r2 == 0) {
                            r = -1;
                        } else {
                            G6Rc *r3 = (G6Rc *)graphic_get_xywh(f);
                            if (r3 == 0) {
                                r = -1;
                            } else {
                                G6Pl2k *q = new G6Pl2k(pa, pb, r0, r1, r2, r3);
                                s->p = q;
                                if (q == 0) {
                                    r = -1;
                                } else {
                                    lom_cst(8, &(s->kind),  (2));
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return r;
}
