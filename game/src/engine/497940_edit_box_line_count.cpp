#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
#pragma intrinsic(strlen)
int G6Tx::edit_box_line_count()
{
    int cnt = 0;
    int i;
    int last = strlen(text) - 1;
    i = 0;
    if (last >= 0) {
        do {
            int w = font->font_line_break_length(text + i, x);
            i += w;
            char c = text[i];
            if (c == 0x20 || c == 0xa || w <= 0)
                i++;
            cnt++;
        } while (i <= last);
    }
    return cnt;
}
