#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/ui_sound.h"
int G4CUi::cursor_set_type(unsigned a)
{
    f178 &= 0xfffffffd;
    if (f16c >= 0)
        f16c = ShowCursor(0);
    if ((int)a >= 0 && (int)a < 0x4e) {
        int old = fe8;
        fe8 = a;
        if (f170 != 0)
            f170->imp_player_set_sequence(a);
        cursor_redraw();
        return old;
    }
    return fe8;
}
