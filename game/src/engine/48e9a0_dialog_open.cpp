#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/window_imports.h"
#include "../../include/lom/lp64.h"
extern char imp_table[];
int G5Win::dialog_open(lom_iptr a)
{
    int k = 0;
    *(lom_iptr *)this = a;
    g_583610w = 0;
    if (g5_unit != 0)
        g5_unit->f4d09a0((((lom_win *)(this))->f0c[0].f0), (int *)(((lom_win *)(this))->f0c[0].f4), 0);
    if (0 < (((lom_win *)(this))->f50)) {
        do {
            int o = k * LOM_URSZ;
            G5ImpP *p = ((G5ImpY *)&imp_table)->graphic_get_edit_box(LOM_UR_ID((((lom_win *)(this))->f4c) + o));
            if (p != 0 && p->g10 != 0) {
                int f;
                if (k == 0 && g_583610w == 0) {
                    g_583610w = (((lom_win *)(this))->f4c);
                    f = 1;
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
        } while (k < (((lom_win *)(this))->f50));
    }
    return g_5aa128 = 1;
}
