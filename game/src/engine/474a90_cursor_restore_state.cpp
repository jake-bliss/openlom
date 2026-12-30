#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/ui_sound.h"
void G4CUi::cursor_restore_state(G4CCur *in)
{
    SetCursor(in->h);
    unsigned u = in->f;
    f178 = u;
    if ((u & 2) != 0) {
        cursor_show_system();
        return;
    }
    cursor_set_type(in->a);
}
