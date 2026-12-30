#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/ui_sound.h"
void G4CSndObj::sound_play_smart(int v)
{
    int hit = 0;
    G4CSn **p;
    int *e;
    int n;
    unsigned fl;
    f1398 = -2;
    sound_stop_owner_channels();
    f13ac = 0;
    f1398 = -2;
    f139c = v;
    f13a0 = f136c;
    p = slotA;
    e = &entA[0][0];
    for (n = 5; n != 0; n--, p++, e += 7) {
        if (*p != 0) {
            if ((*p)->st(&fl) == (int)0x88780096)
                (*p)->restore();
            if (((fl & 5) != 0 && *e == -1) || *e == -2)
                hit = 1;
        }
    }
    if (hit != 0)
        f13a0 = (f136c - 0x9c4) / 2 + f136c;
    g_585408.f478c00(g_585408.f139c);
}
