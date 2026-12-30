#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/ui_sound.h"
void G4CSndObj::sound_stop_all_channels()
{
    if (lom_cld(8, &(f13b4)) != 0) {
        G4CSn **p = slotA;
        int *p2 = &entA[0][0];
        int n = 5;
        do {
            if (*p != 0) {
                (*p)->stop();
                (*p)->rel();
                *p = 0;
                int *p4 = p2;
                for (int k = 7; k != 0; k--) {
                    *p4 = -1;
                    p4++;
                }
            }
            p++;
            p2 += 7;
            n--;
        } while (n != 0);
    }
}
