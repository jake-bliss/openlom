#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/ui_sound.h"
int G4CSndObj::sound_stop_owner_channels()
{
    if (lom_cld(8, &(f13b4)) == 0)
        return 0;
    {
        G4CSn **p4 = slotA;
        int *p2 = &entA[0][0];
        int n = 5;
        do {
            if (*p2 == f1398 && *p4 != 0) {
                (*p4)->stop();
                (*p4)->rel();
                *p4 = 0;
                int *p5 = p2;
                for (int k = 7; k != 0; k--) {
                    *p5 = -1;
                    p5++;
                }
            }
            p4++;
            p2 += 7;
            n--;
        } while (n != 0);
        return 1;
    }
}
