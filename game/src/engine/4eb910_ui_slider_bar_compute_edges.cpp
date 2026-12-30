#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap19_2.h"

#include "../../include/lom/game/map/terrain.h"
void G9Lo::ui_slider_bar_compute_edges()
{
    int k = 1;
    int off = 0;
    int acc = 0;
    if ((flags & k) != 0) {
        e[0] = x8 + s154;
        if (k <= n) {
            int *p = &e[1];
            do {
                acc += w[((lom_cm(lom_offmap19_2_v, lom_offmap19_2_s, 19, 20 + lom_ix(k - 1) * 4) - 20) / 4)];
                *p = (int)((double)acc * d70 - -0.5) + off + s154 + x8;
                off += o30->e;
                k++;
                p++;
            } while (k <= n);
        }
        e[k] = x10 + s154 + x8 - 1;
    } else {
        e[0] = x4 + s150;
        if (k <= n) {
            int *p = &e[1];
            do {
                acc += w[((lom_cm(lom_offmap19_2_v, lom_offmap19_2_s, 19, 20 + lom_ix(k - 1) * 4) - 20) / 4)];
                *p = (int)((double)acc * d70 - -0.5) + off + x4 + s150;
                off += o30->d;
                k++;
                p++;
            } while (k <= n);
        }
        e[k] = xc + x4 + s150 - 1;
    }
}
