#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
#include "../../include/lom/lp64.h"
void G5Ui::dialog_clear_items()
{
    (((lom_win *)(this))->f50) = 0;
    for (int i = 0; i < (((lom_win *)(this))->f54); i++)
        lom_cst(8, &((((lom_urec *)((((lom_win *)(this))->f4c) + i * ((int)sizeof(lom_urec))))->id)),  (-1));
    lom_cst(8, &((((lom_win *)(this))->f0c[0].f0)),  (0));
    lom_cst(8, &((((lom_win *)(this))->f0c[1].f0)),  (0));
    lom_cst(8, &((((lom_win *)(this))->f0c[2].f0)),  (0));
    lom_cst(8, &((((lom_win *)(this))->f0c[3].f0)),  (0));
    (((lom_win *)(this))->f3c) = 0;
    (((lom_win *)(this))->f40) = 0;
    (((lom_win *)(this))->f44) = 0;
    (((lom_win *)(this))->f48) = 0;
    (((lom_win *)(this))->f08) = -1;
}
