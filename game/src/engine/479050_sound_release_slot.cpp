#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/ui_sound.h"
void G4CS::sound_release_slot(int *dst, G4CRel **pp)
{
    G4CRel *o = *pp;
    if (o != 0) {
        o->rel();
        *pp = 0;
        for (int i = 7; i != 0; i--)
            *dst++ = -1;
    }
}
