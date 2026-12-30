#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/game/items/artifacts.h"
#include "../../include/lom/types/sound_manager.h"
void G1DImp::fx_set_stop_sound()
{
    if (wc != -1) {
        ((SoundManager *)((char *)&g_584ae8 + (2592)))->f1398 = lom_cld(8, &(wc));
        ((SoundManager *)((char *)&g_584ae8 + (2592)))->sound_stop_owner_channels();
        lom_cst(8, &(wc),  (-1));
    }
}
