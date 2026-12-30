#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
int G9Dlg::script_window_open(void *inst, void *parent)
{
    if (h != 0) {
        if (IsWindow(h) != 0) {
            ShowWindow(h, 0);
            ShowWindow(h, 5);
            f4c97d0();
            ((G9Rs *)&g_584ae8)->f504ce0(1, 0);
            return 0;
        }
    }
    h = CreateDialogParamA(inst, (const char *)0x66, parent, script_console_dlg_proc, 0);
    if (h == 0)
        return 0;
    ShowWindow(h, 5);
    f4c97d0();
    return 1;
}
