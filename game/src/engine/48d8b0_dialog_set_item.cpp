#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
#include "../../include/lom/lp64.h"
int G5Ui::dialog_set_item(int i, unsigned a, int b, int c, int d, lom_iptr e, int f, lom_iptr g, int h, lom_iptr j)
{
    if (-1 < i && i < (((lom_win *)(this))->f50)) {
        int o = i * LOM_URSZ;
        lom_cst(8, &((((lom_urec *)((((lom_win *)(this))->f4c) + o))->id)),  (a));
        lom_cst(8, &((((lom_urec *)((((lom_win *)(this))->f4c) + o))->x)),  (b));
        LOM_UR_Y((((lom_win *)(this))->f4c) + o) = c;
        LOM_UR_W8((((lom_win *)(this))->f4c) + o) = 0;
        lom_iptr q = (((lom_win *)(this))->f4c);
        lom_cst(8, &((((lom_urec *)(q + o))->t[0].tag)),  (d));
        LOM_UR_VAL(q + o, 0) = e;
        q = (((lom_win *)(this))->f4c);
        lom_cst(8, &((((lom_urec *)(q + o))->t[1].tag)),  (f));
        LOM_UR_VAL(q + o, 1) = g;
        q = (((lom_win *)(this))->f4c);
        lom_cst(8, &((((lom_urec *)(q + o))->t[2].tag)),  (h));
        LOM_UR_VAL(q + o, 2) = j;
        LOM_UR_OWN((((lom_win *)(this))->f4c) + o) = LOM_P2I(this);
        int *r = ((G5ResY *)&g_res)->f5005f0(a);
        if (r != 0) {
            ((WinRec *)r)->f7c = i;
            ((WinRec *)r)->f78 = lom_p2i(this);
        }
        return 1;
    }
    return 0;
}
