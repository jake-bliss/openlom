#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/ui_sound.h"
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount(void);
#include "../../include/lom/direct.h"
struct D1R {
    int l, t, r, b;
    D1R() { g_583650 += 0x10; b = 0; r = 0; t = 0; l = 0; }
    ~D1R() { g_583650 -= 0x10; }
};
struct D1UiP : G4CUi {
    D1R tooltip_build_surface(unsigned a, unsigned b, char *c, int e) __asm__("__ZN4E1Ui21tooltip_build_surfaceEjjPci");
    void tooltip_set_pending(unsigned a, unsigned b, char *c, int d, int e);
};
void D1UiP::tooltip_set_pending(unsigned a, unsigned b, char *c, int d, int e)
{
    D1R rc;
    if (*(int *)&p3c[0] != 0) {
        rc = tooltip_build_surface(a, b, c, e);
        if (d == 0)
            f38 = 1;
        else
            f38 = 2;
        *(unsigned long *)((char *)this + ( 280 )) = GetTickCount();
    }
}
