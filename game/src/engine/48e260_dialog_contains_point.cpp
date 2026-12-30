#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/direct.h"
int G5Win::dialog_contains_point(int a, int b, int c, int d)
{
    G5Rect r;
    this->dialog_bounds(&r);
    if (PtInRect(&r, a, b) != 0)
        return 1;
    int k = 0;
    if (0 < (((lom_win *)(this))->f50)) {
        int o = 0;
        for (; k < (((lom_win *)(this))->f50); k++, o += LOM_URSZ) {
            G5Win *e = (G5Win *)((((lom_win *)(this))->f4c) + o);
            if (e->dialog_item_hit_test(a, b, (((lom_win *)(this))->f3c), (((lom_win *)(this))->f40)) != 0)
                return 1;
        }
        return 0;
    }
    return 0;
}
