#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
#include "../../include/lom/lp64.h"
extern char imp_table[];
int *G5Ui::dialog_background_image()
{
    return ((G5ImpY *)&imp_table)->graphic_get_doodad((((lom_win *)(this))->f08));
}
