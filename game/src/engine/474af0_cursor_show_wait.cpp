#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/ui_sound.h"
void G4CUi::cursor_show_wait()
{
    f178 = 2;
    void *h = LoadCursorA(0, (const char *)0x7f02);
    SetCursor(h);
    cursor_redraw();
}
