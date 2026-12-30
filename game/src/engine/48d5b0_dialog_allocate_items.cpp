#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
#include "../../include/lom/lp64.h"
int G5Ui::dialog_allocate_items(int n)
{
    dialog_free_items();
    lom_iptr p = LOM_P2I(eng_dbg_alloc(n * LOM_URSZ, eng_dbg_file, 0x3fa, 0));
    (((lom_win *)(this))->f4c) = p;
    if (p == 0)
        return 0;
    (((lom_win *)(this))->f50) = 0;
    (((lom_win *)(this))->f54) = n;
    for (int i = 0; i < (((lom_win *)(this))->f54); i++)
        lom_cst(8, &((((lom_urec *)((((lom_win *)(this))->f4c) + i * ((int)sizeof(lom_urec))))->id)),  (-1));
    return 1;
}
