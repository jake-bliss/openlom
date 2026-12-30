#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/ui_sound.h"
void G4CA::sound_set_terrain_ambience(int v)
{
    f788 = v;
    sound_stop_ambient_loop();
    if (v >= 0 && v <= 9)
        sound_play_ambient_loop(v);
}
