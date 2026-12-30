#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/tips_text.h"
struct E1Wrap : E1Font {
    void font_draw_wrapped_text(void *o, char *s, int *r, int align, int lim, int skip);
};
extern char g_55aee0[];
void E1Wrap::font_draw_wrapped_text(void *o, char *s, int *r, int align, int lim, int skip)
{
    int last = strlen(s) - 1;
    int w = r[2];
    if (w >= p4) {
        int y = r[1];
        int x = r[0];
        int ry = y, rx = x;
        int pos = 0;
        if (skip > 0) {
            do {
                int n = font_line_break_length(s + pos, w);
                pos += n;
                if (s[pos] == ' ' || s[pos] == '\n' || n <= 0)
                    pos++;
            } while (--skip != 0);
        }
        if (pos <= last) {
            do {
                char *p = s + pos;
                int n = font_line_break_length(p, w);
                int d = w - font_text_width(p, n);
                switch (align) {
                case 2:
                    skip = d / 2;
                    break;
                case 1:
                    skip = 0;
                    break;
                case 0:
                    skip = d;
                    break;
                }
                if (n + pos > last + 1)
                    n = last - pos + 1;
                if (pos < 0) {
                    if (0 < n + pos) {
                        int t = -pos;
                        int pw = font_text_width(p, t);
                        pos += t;
                        x += pw;
                        n -= t;
                    }
                    if (pos < 0)
                        goto skipdraw;
                }
                rx = f47f0a0(o, s + pos, skip + x, y, n, 0, lim - pos);
            skipdraw:
                pos += n;
                ry = y;
                if (s[pos] == ' ' || s[pos] == '\n' || n <= 0)
                    pos++;
                y += h;
            } while (y + h <= r[1] + r[3] && ((x = r[0]), pos <= last));
        }
        if (lim == last + 1 && lim >= 0)
            f47f0a0(o, g_55aee0, rx, ry, 1, 0, 0);
    }
}
