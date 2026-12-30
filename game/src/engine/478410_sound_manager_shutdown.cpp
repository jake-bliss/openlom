#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/ui_sound.h"
int G4CSndObj::sound_manager_shutdown()
{
    timeKillEvent(*(unsigned *)((char *)this + (5080)));
    G4CSn **a;
    G4CSn **b;
    G4CSn **c;
    int n;
    if (f13b4 != 0) {
        a = slotA;
        for (n = 5; n != 0; n--, a++) {
            if (*a != 0) {
                (*a)->rel();
                *a = 0;
            }
        }
        b = slotB;
        for (n = 0x32; n != 0; n--, b++) {
            if (*b != 0) {
                sound_subtract_buffer_bytes(*b);
                (*b)->rel();
                *b = 0;
            }
        }
        c = slotC;
        for (n = 5; n != 0; n--, c++) {
            if (*c != 0) {
                sound_subtract_buffer_bytes(*c);
                (*c)->rel();
                *c = 0;
            }
        }
        char *o = (char *)this + (4456);
        for (n = 2; n != 0; n--, o += (312)) {
            if (((G4CPtr *)o)->fp != 0)
                ((G4CPtr *)o)->snd_stream_close();
        }
        ((G4CSn *)f13b4)->rel();
        f13b4 = 0;
    }
    return 1;
}
