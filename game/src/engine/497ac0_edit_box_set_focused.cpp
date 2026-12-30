#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
#pragma intrinsic(strlen)
void G6Tx::edit_box_set_focused(int on)
{
    if (on != 0) {
        if (text != 0 && n10 > 0) {
            len = strlen(text);
            edit_box_save_text();
        }
    } else {
        len = -1;
    }
}
