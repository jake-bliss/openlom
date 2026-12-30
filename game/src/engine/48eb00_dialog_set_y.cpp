#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
#include "../../include/lom/lp64.h"
void G5Win::dialog_set_y(int a)
{
    int k = 0;
    (((lom_win *)(this))->f40) = a;
    if (0 < (((lom_win *)(this))->f50)) {
        int o = 0;
        do {
            G5Win *w = (G5Win *)((G5ResY *)&g_res)->f5005f0(LOM_UR_ID((((lom_win *)(this))->f4c) + o));
            if (w != 0) {
                w->dialog_set_x(LOM_UR_X((((lom_win *)(this))->f4c) + o) + (((lom_win *)(this))->f3c));
                w->dialog_set_y(LOM_UR_Y((((lom_win *)(this))->f4c) + o) + (((lom_win *)(this))->f40));
            }
            k++;
            o += LOM_URSZ;
        } while (k < (((lom_win *)(this))->f50));
    }
}
