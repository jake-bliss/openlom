#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/game/items/artifacts.h"
#include "../../include/lom/types/sound_manager.h"
void G1DImp::fx_play_start_sound(int t)
{
    int v = PF((G1DSp *)g_5cd334.aura_type_table_get(w8), int, 68);
    if (v > -1) {
        lom_cst(8, &(wc),  (t + 2000));
        ((SoundManager *)((char *)&g_584ae8 + (2592)))->f13a8 = 0;
        ((SoundManager *)((char *)&g_584ae8 + (2592)))->f13a0 = ((SoundManager *)((char *)&g_584ae8 + (2592)))->f136c;
        ((SoundManager *)((char *)&g_584ae8 + (2592)))->f139c = v;
        ((SoundManager *)((char *)&g_584ae8 + (2592)))->f1398 = lom_cld(8, &(wc));
        ((SoundManager *)((char *)&g_584ae8 + (2592)))->f13ac = 1;
        ((SoundManager *)((char *)&g_584ae8 + (2592)))->f478c00(v);
    }
}
