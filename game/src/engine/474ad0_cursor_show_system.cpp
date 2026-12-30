#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/ui_sound.h"
void G4CUi::cursor_show_system()
{
    if (f16c < 0)
        f16c = ShowCursor(1);
}
