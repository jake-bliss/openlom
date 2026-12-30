#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/ui_sound.h"
void G4CSndObj::sound_release_idle_dynamic_slots()
{
    int n = 5;
    int *p4 = &entC[0][1];
    G4CSn **p3 = slotC;
    unsigned loc;
    do {
        if (*p3 != 0) {
            (*p3)->st(&loc);
            if ((loc & 5) == 0) {
                sound_subtract_buffer_bytes(*p3);
                ((G4CS *)this)->sound_release_slot(p4 - 1, (G4CRel **)p3);
                *p4 = -1;
            }
        }
        p3++;
        p4 += 7;
        n--;
    } while (n != 0);
}
