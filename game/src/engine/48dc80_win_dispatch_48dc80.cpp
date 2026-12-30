#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
#include "../../include/lom/lp64.h"
void G5Win::f48dc80(int a, unsigned b, int c)
{
    G5Win *t = this;
    do {
        int o = 0;
        if (g_583614 != 0) {
            if (g_583614->dialog_item_hit_test(b, c, (((lom_win *)(t))->f3c), (((lom_win *)(t))->f40)) == 0) {
                g_583614->f48e470(0x202, b, c);
                ReleaseCapture();
                g_583614 = 0;
            }
        }
        int k = 0;
        if (0 < (((lom_win *)(t))->f50)) {
            do {
                if (((G5Win *)((((lom_win *)(t))->f4c) + o))->dialog_item_hit_test(b, c, (((lom_win *)(t))->f3c), (((lom_win *)(t))->f40)) == 0)
                    ((G5Win *)((((lom_win *)(t))->f4c) + o))->f48dbf0(a, b, c);
                k = k + 1;
                o = o + LOM_URSZ;
            } while (k < (((lom_win *)(t))->f50));
        }
        t = (G5Win *)(((lom_win *)(t))->f00);
    } while (t != 0);
}
