#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
#include "../../include/lom/types/sound_manager.h"
void G6Pl3::button_set_pressed(int on)
{
    if (on != 0) {
        d |= 1;
        if (f > -1) {
            g_5867b0 = 0;
            g_5867a8 = g_586774;
            g_5867a4 = f;
            g_5867a0 = -1;
            g_5867b4 = 0;
            ((SoundManager *)&g_585408)->f478c00(f);
        }
    } else
        d &= ~1;
}
