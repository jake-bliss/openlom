#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/ui_sound.h"
#include "../../include/lom/lp64.h"
void G4CSndObj::sound_play_ambient_loop(int i)
{
    if (lom_cld(8, &(f13b4)) != 0 && -0x9c4 < f1374) {
        int id = *LOM_I2P(int *, ( ( lom_ix ( i * 0xd0 + 0x78c ) - 1932 ) / 208 * 224 + 2184 ) + LOM_P2I(this));
        if (id == -1) {
            sound_stop_ambient_loop();
            return;
        }
        G4CSn **p = &f780;
        if (sound_load_wav_buffer(id, (int *)p) == 0) {
            sound_stop_ambient_loop();
            return;
        }
        (*p)->vol(f1378);
        (*p)->play(0, 0, 1);
    }
}
