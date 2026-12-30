#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
#include "../../include/lom/lp64.h"
int G5Ui::dialog_has_items()
{
    return (((lom_win *)(this))->f4c) != 0;
}
