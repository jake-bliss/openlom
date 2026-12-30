#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/ui_sound.h"
int G4CT::font_text_width(unsigned char *s, int n)
{
    int r = b + d;
    int dd = d;
    for (int i = 0; i < n; i++) {
        int t;
        if (i == n - 1)
            t = ent[s[i]].c - b;
        else
            t = ent[s[i]].f0;
        r = r + (t + dd);
    }
    return r;
}
