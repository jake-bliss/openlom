#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
#include "../../include/lom/lp64.h"
void G6Win::dialog_set_focus_item(int i)
{
    if (i < 0 || i >= (((lom_win *)(this))->f50)) {
        g_583610w = 0;
    } else {
        g_583610w = (((lom_win *)(this))->f4c) + i * LOM_URSZ;
        G5ImpP *p = ((G5ImpY *)&imp_table)->graphic_get_edit_box(LOM_UR_ID((((lom_win *)(this))->f4c) + i * LOM_URSZ));
        if (p != 0)
            p->edit_box_set_focused(1);
    }
}
