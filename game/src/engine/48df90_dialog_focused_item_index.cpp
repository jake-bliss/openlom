#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
#include "../../include/lom/lp64.h"
extern lom_iptr dialog_focused_item;
int __fastcall dialog_focused_item_index(lom_iptr p)
{
    if (dialog_focused_item != 0) {
        int i = 0;
        if (0 < (((lom_win *)(p))->f50)) {
            lom_iptr q = (((lom_win *)(p))->f4c);
            for (; i < (((lom_win *)(p))->f50); i++, q += LOM_URSZ) {
                if (dialog_focused_item == q)
                    return i;
            }
        }
    }
    return -1;
}
