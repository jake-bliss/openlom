#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/ui_sound.h"
#ifdef __LP64__
void G4CGfx::display_shutdown()
{
    if (dd != 0) {
        for (int i = 4; i >= 1; i--) {
            G4CSurf *p1 = surf[i];
            if (p1 != 0) {
                p1->rel();
                surf[i] = 0;
            }
        }
        dd->v2();
        dd = 0;
    }
}
#else
void G4CGfx::display_shutdown()
{
    if (dd != 0) {
        G4CSurf **p3 = (G4CSurf **)((char *)this + 0x6a8);
        int n = 4;
        do {
            G4CSurf *p1 = p3[-5];
            if (p1 != 0) {
                p1->rel();
                p3[-5] = 0;
            }
            p1 = *p3;
            if (p1 != 0) {
                p1->rel();
                *p3 = 0;
            }
            p3--;
            n--;
        } while (n != 0);
        dd->v2();
        dd = 0;
    }
}
#endif
