#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
#include "../../include/lom/lp64.h"
extern char g_5a7aa4[];
int G5Win::dialog_close(int a)
{
    g_5aa128 = 1;
    g_583610w = 0;
    g_583614 = 0;
    G5Rect lr;
    G5Rect *r = this->dialog_bounds(&lr);
    ((G5Rg2 *)&g_5a7aa4)->dirty_region_add_rect(*r);
    g_5a7a38 = 0;
    g_5a7a40 = 0;
    g_5a7a44 = 0;
    int k = 0;
    if (0 < (((lom_win *)(this))->f50)) {
        int o = 0;
        do {
            G5Win *w = (G5Win *)((G5ResY *)&g_res)->f5005f0(LOM_UR_ID((((lom_win *)(this))->f4c) + o));
            if (w != 0)
                w->dialog_close(a);
            k++;
            o += LOM_URSZ;
        } while (k < (((lom_win *)(this))->f50));
    }
    if (g5_unit != 0)
        g5_unit->f4d09a0((((lom_win *)(this))->f0c[1].f0), (int *)(((lom_win *)(this))->f0c[1].f4), 0);
    return 1;
}
