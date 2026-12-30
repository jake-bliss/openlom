#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
#include "../../include/lom/lp64.h"
int G5Ui::dialog_add_blank_item()
{
    if ((((lom_win *)(this))->f4c) != 0) {
        int n = (((lom_win *)(this))->f50);
        if (n < (((lom_win *)(this))->f54)) {
            int o = n * LOM_URSZ;
            lom_cst(8, &((((lom_urec *)(o + (((lom_win *)(this))->f4c)))->id)),  (-1));
            lom_cst(8, &((((lom_urec *)((((lom_win *)(this))->f4c) + o))->x)),  (0));
            LOM_UR_Y((((lom_win *)(this))->f4c) + o) = 0;
            LOM_UR_W8((((lom_win *)(this))->f4c) + o) = 0;
            lom_cst(8, &((((lom_urec *)((((lom_win *)(this))->f4c) + o))->t[0].tag)),  (0));
            lom_cst(8, &((((lom_urec *)((((lom_win *)(this))->f4c) + o))->t[1].tag)),  (0));
            lom_cst(8, &((((lom_urec *)((((lom_win *)(this))->f4c) + o))->t[2].tag)),  (0));
            LOM_UR_OWN((((lom_win *)(this))->f4c) + o) = LOM_P2I(this);
            (((lom_win *)(this))->f50) = (((lom_win *)(this))->f50) + 1;
            return n;
        }
    }
    return -1;
}
