#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
int G6Tx::edit_box_visible_lines()
{
    if (font == 0)
        return 0;
    if (font->h == 0)
        return 0;
    return y / font->h;
}
