#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
int G6Tx::edit_box_scroll_down()
{
    int c=cur; if (c + 1 < edit_box_line_count() && (fl & 1)) cur = c + 1; return cur;
}
