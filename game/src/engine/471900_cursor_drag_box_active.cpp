#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/ui_sound.h"
int G4CUi::cursor_drag_box_active()
{
    if (f188 != 0 && f18c + f4 - 2 < f194 && f190 + f8 - 2 < f198)
        return 1;
    return 0;
}
