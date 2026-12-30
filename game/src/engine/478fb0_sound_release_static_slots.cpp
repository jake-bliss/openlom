#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/ui_sound.h"
void G4CS::sound_release_static_slots()
{
    int n = 0x32;
    int *e = (int *)((char *)this + (620));
    int **sp = (int **)((char *)this + (40));
    do {
        if (*sp != 0)
            sound_subtract_buffer_bytes(*sp);
        sound_release_slot(e, (G4CRel **)sp);
        sp++;
        e += 7;
        n--;
    } while (n != 0);
}
