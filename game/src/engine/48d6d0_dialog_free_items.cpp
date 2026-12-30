#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
#include "../../include/lom/lp64.h"
extern lom_iptr dialog_focused_item;
void G5Ui::dialog_free_items()
{
    lom_iptr p = (((lom_win *)(this))->f4c);
    if (p != 0) {
        if (dialog_focused_item != 0) {
            for (int i = 0; i < (((lom_win *)(this))->f54); i++, p += LOM_URSZ) {
                if (dialog_focused_item == p) {
                    dialog_focused_item = 0;
                    break;
                }
            }
        }
        if ((((lom_win *)(this))->f4c) != 0)
            eng_dbg_free(LOM_I2P(void *, (((lom_win *)(this))->f4c)), eng_dbg_file, 0x3f6, 0);
        (((lom_win *)(this))->f4c) = 0;
        (((lom_win *)(this))->f50) = 0;
        (((lom_win *)(this))->f54) = 0;
    }
}
