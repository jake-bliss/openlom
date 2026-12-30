#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/ui_sound.h"
void G4CSf::sound_set_effects_volume(int v)
{
    if (lom_cld(8, &(f13b4)) != 0)
        f136c = v;
}
