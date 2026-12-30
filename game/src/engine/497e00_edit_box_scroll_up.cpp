#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
int G6Tx::edit_box_scroll_up()
{
    int n = cur - 1;
    if (n > -1 && (fl & 1))
        cur = n;
    return cur;
}
