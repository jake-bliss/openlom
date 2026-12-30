#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
#include "../../include/lom/lp64.h"
lom_iptr G5Ui::dialog_item_at(int i)
{
    if (i >= 0 && i < (((lom_win *)(this))->f50))
        return (((lom_win *)(this))->f4c) + i * LOM_URSZ;
    return 0;
}
