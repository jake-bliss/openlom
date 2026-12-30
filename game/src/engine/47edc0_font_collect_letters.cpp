#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/ui_sound.h"
int G4CFnt::font_collect_letters(int x, int y, char *str)
{
    if (s != 0 && str != 0) {
        int n = (int)strlen(str);
        int a = adv;
        if (x >= 0 && n * a + x <= s->w && y >= 0 && h + y <= s->h) {
            int i = 0;
            int cx = x;
            if (0 < n) {
                do {
                    unsigned char c = str[i];
                    f47eb90(c, cx, y);
                    i = i + 1;
                    g[c].a0 = g[c].b2;
                    cx = cx + a;
                } while (i < n);
            }
            return 1;
        }
    }
    return 0;
}
