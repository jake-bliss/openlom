#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
#include "../../include/lom/lp64.h"
int G6Win::dialog_set_position(int x, int y)
{
    if (x < 0)
        x = (0x280 - (((lom_win *)(this))->f44)) / 2;
    if (y < 0)
        y = (0x1e0 - (((lom_win *)(this))->f48)) / 2;
    (((lom_win *)(this))->f3c) = x;
    (((lom_win *)(this))->f40) = y;
    if (((WinRec *)this)->f78 != 0) {
        int *p = (int *)((G5Ui *)((WinRec *)this)->f78)->dialog_item_at(((WinRec *)this)->f7c);
        if (p != 0) {
            int t = p[(2)];
            this->dialog_set_x((((lom_win *)(((WinRec *)this)->f78))->f3c) + *p);
            this->dialog_set_y((((lom_win *)(((WinRec *)this)->f78))->f40) + t);
        }
    }
    int i = 0;
    if (0 < (((lom_win *)(this))->f50)) {
        do {
            G6Win *w = (G6Win *)((G5ResY *)&g_res)->f5005f0(LOM_UR_ID((((lom_win *)(this))->f4c) + i * LOM_URSZ));
            if (w != 0) {
                w->dialog_set_x(LOM_UR_X((((lom_win *)(this))->f4c) + i * LOM_URSZ) + (((lom_win *)(this))->f3c));
                w->dialog_set_y(LOM_UR_Y((((lom_win *)(this))->f4c) + i * LOM_URSZ) + (((lom_win *)(this))->f40));
            }
            i++;
        } while (i < (((lom_win *)(this))->f50));
    }
    return 1;
}
