#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/ui_sound.h"
void G4CSndObj::sound_stop_ambient_loop()
{
    if (lom_cld(8, &(f13b4)) != 0) {
        G4CSn *p1 = f780;
        if (p1 != 0) {
            p1->stop();
            sound_subtract_buffer_bytes(f780);
            f780->rel();
            f780 = 0;
        }
        p1 = f784;
        if (p1 != 0) {
            p1->stop();
            sound_subtract_buffer_bytes(f784);
            f784->rel();
            f784 = 0;
        }
    }
}
