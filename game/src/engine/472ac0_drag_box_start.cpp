#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/ui_sound.h"
void G4CUi::drag_box_start()
{
    int x = fec;
    int y = ff0;
    f18c = f194 = f180 = x;
    f190 = f198 = f184 = y;
    f188 = 1;
    ((G4CRes *)&g_res)->f503040(6);
}
