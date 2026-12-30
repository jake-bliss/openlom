#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
int G6Tx::edit_box_set_start_line(int v)
{
    int r = edit_box_visible_lines();
    int t = edit_box_line_count();
    if (v < t && v > -1) {
        t -= r;
        if (v > t)
            v = t;
        cur = v;
    }
    return cur;
}
