#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/ui_sound.h"
void G4CSndObj::sound_ambient_tick(int i)
{
    if (f13b4 != 0) {
        int u = i;
        if (u >= 0 && u <= 9) {
            G4CSn *p1 = f784;
            if (p1 != 0) {
                p1->st((unsigned *)&i);
                if ((i & 5) != 0)
                    return;
            }
            int v = f53a110() * blk[u].a[0x33];
            sound_play_ambient_effect_random_pan(u, blk[u].a[v / 0x8000 + 1]);
        }
    }
}
