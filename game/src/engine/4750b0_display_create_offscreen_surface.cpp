#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/ui_sound.h"
int G4CGfx::display_create_offscreen_surface(int i, int w, int h, int bpp)
{
    G4CSurf **slot = &surf[i];
    if (*slot != 0) {
        (*slot)->rel();
        *slot = 0;
    }
    G4CDesc d;
    if (bpp == 8) {
        d.bpp = 8;
        d.rm = 0;
        d.gm = 0;
        d.bm = 0;
        d.size = 0x6c;
        d.flags = 0x1007;
        d.caps = 0x840;
        d.w = w;
        d.h = h;
        d.pfsize = 0x20;
        d.pfflags = 0x60;
        if (dd->create(&d, slot, 0) != 0)
            return 0;
    }
    if (bpp == 0x10) {
        d.size = 0x6c;
        d.flags = 7;
        d.caps = 0x840;
        d.w = w;
        d.h = h;
        if (dd->create(&d, slot, 0) != 0)
            return 0;
    }
    int *p1 = (int *)((char *)this + i * 0x6c + (2016));
    int *p4 = p1;
    for (int n = 0x1b; n != 0; n--)
        *p4++ = 0;
    *p1 = 0x6c;
    return 1;
}
