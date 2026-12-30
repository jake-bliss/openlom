#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
void G9Dlg::script_window_clear_list()
{
    if (h != 0)
        SendDlgItemMessageA(h, 0x3ea, 0x184, 0, 0);
}
