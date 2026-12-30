#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
void G9Dlg::script_window_hide()
{
    if (h != 0) {
        ShowWindow(h, 0);
        g_584d58 = 0;
        PostMessageA(0, 0x1c, 1, 0);
        ((G9Rs *)&g_584ae8)->display_present_back_buffer();
    }
}
