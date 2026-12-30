#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/ui_sound.h"
int G4CS2::sound_find_free_channel()
{
    int ok = 0;
    int i;
    G4CSn **p;
    unsigned loc;
    for (i = 0, p = slot; i < 5; i++, p++) {
        G4CSn *o = *p;
        if (o == 0)
            goto L1;
        o->st(&loc);
        if ((loc & 1) == 0) {
            slot[i]->rel();
            slot[i] = 0;
            int *q = &ent[0][0] + i * 7;
            int k = 7;
            do {
                *q++ = -1;
                k--;
            } while (k != 0);
            goto L1;
        }
    }
    goto L2;
L1:
    ok = 1;
L2:
    if (ok != 0)
        return i;
    return -1;
}
