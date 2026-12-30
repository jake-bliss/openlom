#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
#include "../../include/lom/lp64.h"
extern char imp_table[];
void G5Win::f48dbf0(int a, unsigned b, int c)
{LOM_UNSHIFTED("src/eng/48dc80_win_dispatch_48dc80.cpp: view unknown step: P:214743@76 + 0x0 as A:__ZN5G5Win7f48dbf0Eiji:t");
    char *p = ((G5ImpY *)&imp_table)->graphic_get_slider((int)(((lom_win *)(this))->f0c[0].f0));
    if (p != 0) {
        *(int *)(p + (280)) = -1;
        return;
    }
    G5ImpO *o = ((G5ImpY *)&imp_table)->graphic_get_button((int)(((lom_win *)(this))->f0c[0].f0));
    if (o != 0) {
        o->button_set_pressed(0);
        return;
    }
    p = ((G5ImpY *)&imp_table)->graphic_get_selection_box((int)(((lom_win *)(this))->f0c[0].f0));
    if (p != 0) {
        *(int *)(p + (568)) = 0;
        return;
    }
    G5Win *w = (G5Win *)((G5ResY *)&g_res)->f5005f0((((lom_win *)(this))->f0c[0].f0));
    if (w != 0)
        w->f48dc80(a, b, c);
}
