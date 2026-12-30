#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/ui_sound.h"
G4CCur G4CUi::cursor_save_state()
{
    G4CCur r;
    r.a = fe8;
    r.h = GetCursor();
    r.f = f178;
    return r;
}
