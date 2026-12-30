#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
#include "../../include/lom/types/sound_manager.h"
void G7Nb::f4b4200()
{
    ((SoundManager *)&g_585408)->snd_play_file_on_slot(((G7Music *)this)->stream[0].name, 0);
}
