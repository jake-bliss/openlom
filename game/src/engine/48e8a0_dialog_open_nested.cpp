#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
#include "../../include/lom/lp64.h"
extern char g_5a7aa4[];
extern char imp_table[];
int G5Win::dialog_open_nested()
{
    g5_unit->f4d09a0((((lom_win *)(this))->f0c[0].f0), (int *)(((lom_win *)(this))->f0c[0].f4), 0);
    int k = 0;
    if (0 < (((lom_win *)(this))->f50)) {
        int o = 0;
        do {
            G5ImpP *p = ((G5ImpY *)&imp_table)->graphic_get_edit_box(LOM_UR_ID((((lom_win *)(this))->f4c) + o));
            if (p != 0 && p->g10 != 0) {
                int f;
                if (g_583610w == 0) {
                    f = 1;
                    g_583610w = (((lom_win *)(this))->f4c) + o;
                } else {
                    f = 0;
                }
                p->edit_box_set_focused(f);
            }
            G5Win *w = (G5Win *)((G5ResY *)&g_res)->f5005f0(LOM_UR_ID((((lom_win *)(this))->f4c) + o));
            if (w != 0) {
                w->dialog_set_x(LOM_UR_X((((lom_win *)(this))->f4c) + o) + (((lom_win *)(this))->f3c));
                w->dialog_set_y(LOM_UR_Y((((lom_win *)(this))->f4c) + o) + (((lom_win *)(this))->f40));
                w->dialog_open_nested();
            }
            k++;
            o += LOM_URSZ;
        } while (k < (((lom_win *)(this))->f50));
    }
    G5Rect lr;
    G5Rect *r = this->dialog_bounds(&lr);
    ((G5Rg2 *)&g_5a7aa4)->dirty_region_add_rect(*r);
    return 1;
}
