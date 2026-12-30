#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
void G9Dlg::script_window_destroy()
{
    if (h != 0) {
        DestroyWindow(h);
        h = 0;
    }
}
