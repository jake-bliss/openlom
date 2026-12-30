#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/ui_sound.h"
void G4CSndObj::sound_set_ambient_volume(int v)
{
    if (lom_cld(8, &(f13b4)) != 0) {
        G4CSn *p1 = f780;
        f1374 = v;
        if (p1 != 0 && v <= -0x9c4) {
            sound_stop_ambient_loop();
            return;
        }
        if (p1 != 0) {
            p1->vol(v);
            return;
        }
        if (g_rec_5a8078[local_player_record_index].state == 2)
            g_5ae958.f47af50();
    }
}
