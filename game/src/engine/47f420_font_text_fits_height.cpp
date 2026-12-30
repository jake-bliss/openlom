#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
struct __attribute__((aligned(8))) G5Txt {
    int f0; char lom_gap_0[4]; int  f4; int  lh;
    int font_line_break_length(const char *s, int a) __asm__("__ZN6G4CFnt22font_line_break_lengthEPci");
    int font_text_fits_height(const char *s, int a, int h, int cnt);
};
int G5Txt::font_text_fits_height(const char *s, int a, int h, int cnt)
{
    const char *t = s;
    int last = strlen(t) - 1;
    int pos = 0;
    s = 0;
    if (cnt > 0) {
        do {
            pos += font_line_break_length(t + pos, a);
        } while (--cnt != 0);
    }
    if (pos > last)
        return 1;
    do {
        int n = font_line_break_length(t + pos, a);
        if (n < 1)
            return 0;
        if (pos + n > last + 1)
            n = last - pos + 1;
        pos += n;
        if (t[pos] == ' ')
            pos++;
        s = (const char *)((int)s + lh);
        if (pos > last)
            return 1;
        if ((int)s + lh > h)
            return 0;
    } while (pos <= last);
    return 1;
}
