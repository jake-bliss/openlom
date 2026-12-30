#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/ui_sound.h"
#include "../../include/lom/direct.h"
void G4CUi::tooltip_tick()
{
    if (f38 == 1) {
        if (GetTickCount() - fb8 > fb0) {
            lom_cst ( 8 , & ( fb8 ) , ( GetTickCount()) ) ;
            f38 = 2;
        }
    } else if (f38 == 2) {
        if (GetTickCount() - fb8 > fb4)
            tooltip_hide();
    }
}
