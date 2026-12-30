#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
#include "../../include/lom/lp64.h"
extern char imp_table[];
G5Rect *G5Win::dialog_bounds(G5Rect *out)
{
    int *p = ((G5ImpY *)&imp_table)->graphic_get_doodad(*(int *)((char *)this + (12)));
    int o = 0;
    int l, t, r, b;
    if (p != 0) {
        l = (((lom_win *)(this))->f3c);
        t = (((lom_win *)(this))->f40);
        r = p[(4)] + -1 + l;
        b = p[(5)] + -1 + t;
    } else {
        l = 0x280;
        t = 0x1e0;
        b = -1;
        r = -1;
    }
    int k = 0;
    if (0 < (((lom_win *)(this))->f50)) {
        do {
            G5Rect lr;
            G5Rect *q = ((G5Win *)((((lom_win *)(this))->f4c) + o))->dialog_item_bounds(&lr);
            if (q->l <= l)
                l = q->l;
            if (q->t <= t)
                t = q->t;
            if (r < q->r)
                r = q->r;
            if (b < q->b)
                b = q->b;
            k++;
            o += LOM_URSZ;
        } while (k < (((lom_win *)(this))->f50));
    }
    out->l = l;
    out->t = t;
    out->r = r;
    out->b = b;
    return out;
}
