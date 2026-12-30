#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/ui_sound.h"
int G4CFnt::font_line_break_length(char *str, int lim)
{
    int acc = 0;
    int i = 0;
    char c = *str;
    if (c != 0) {
        while (c != '\n') {
            if ((int)g[(unsigned char)str[i]].b2 + acc >= lim) {
                if (i < 2)
                    return 1;
                int j = i - 1;
                int r = j;
                int q = i >> 2;
                if (q < 1)
                    return j;
                if (j < q)
                    return j;
                do {
                    if (str[j] == ' ')
                        return j;
                    j = j - 1;
                } while (q <= j);
                return r;
            }
            c = str[i + 1];
            acc = acc + sp + g[(unsigned char)str[i]].a0;
            i = i + 1;
            if (c == 0)
                return i;
        }
    }
    return i;
}
