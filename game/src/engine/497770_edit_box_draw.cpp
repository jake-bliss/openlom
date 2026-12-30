#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
void G6Tx::edit_box_draw(G6Pl *o, int a, int b)
{
    if (text == 0)
        return;
    G6R r(a, b, x, y);
    int f = *(int *)&fl;
    if (f & 4) {
        int v = (edit_box_visible_lines() - edit_box_line_count()) * font->h;
        if (v > 0)
            r.t += v >> 1;
    } else if (f & 8) {
        int c = cur;
        if (c < edit_box_line_count()) {
            if ((unsigned)a24 < 1) {
                int s = a34;
                if (s < 1) {
                    int t30 = a30;
                    r.t += t30 - font->h;
                    if ((unsigned)a2c < 1) {
                        a30 = t30 - 1;
                        a2c = a28;
                    } else {
                        a2c--;
                    }
                    if (a30 < 0) {
                        r.t = b;
                        a30 = font->h - 1;
                        cur = c + 1;
                    }
                } else {
                    if ((unsigned)a2c < 1) {
                        a34 = s - 1;
                        a2c = a28;
                        r.t = s - 1;
                    } else {
                        a2c--;
                        r.t = a34;
                    }
                }
            } else {
                a24--;
            }
        }
    }
    font->f47f230(o, text, &r, p18, len, cur);
}
