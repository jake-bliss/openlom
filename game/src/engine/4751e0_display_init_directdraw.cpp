#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/ui_sound.h"
#ifdef __LP64__
extern void *g_s12_pal;
#endif
int G4CGfx::display_init_directdraw()
{
#ifdef __LP64__
    G4CDDraw **pdd = &dd;
    *pdd = 0;
    surf[0] = surf[1] = surf[2] = surf[3] = surf[4] = 0;
    g_s12_pal = 0;
#else
    int n = 5;
    G4CDDraw **pdd = &dd;
    int *p = (int *)((char *)this + 0x698);
    *pdd = 0;
    do {
        p[-5] = 0;
        *p = 0;
        p++;
        n--;
    } while (n != 0);
#endif
    PF(this, int, 2560) = 0;
    if (g4c_4756f0(g4c_533840(0, pdd, 0), "DirectDrawCreate(NULL,&DDOBJECT,NULL)") == 0)
        return 0;
    int fs = PF(this, int, 1956);
    G4CDDraw *d = *pdd;
    int hr;
    if (fs != 0) {
        if (g4c_4756f0(d->setcoop(PF(this, void *, 832), 0x11), "DDOBJECT->SetCooperativeLevel(hWndMain,DDSCL_EXCLUSIVE|DDSCL_FULLSCREEN)") == 0)
            return 0;
        hr = g4c_4756f0((*pdd)->setmode(0x280, 0x1e0, 0x10), "DDOBJECT->SetDisplayMode(ScreenWidth(),ScreenHeight(),BITS_PER_PIXEL)");
    } else {
        hr = g4c_4756f0(d->setcoop(PF(this, void *, 832), 8), "DDOBJECT->SetCooperativeLevel(hWndMain,DDSCL_NORMAL)");
    }
    if (hr == 0)
        return 0;
    G4CDesc ds;
    ds.size = 0x6c;
    ds.flags = 1;
    ds.caps = 0x200;
    if (g4c_4756f0((*pdd)->create(&ds, &surf[0], 0), "DDOBJECT->CreateSurface(&ddsd,&DDSURFACE[PRIMARY],NULL)") == 0)
        return 0;
    int *q = (int *)((char *)this + (2016));
    int *q2 = q;
    for (int k = 0x1b; k != 0; k--)
        *q2++ = 0;
    *q = 0x6c;
    ((G4CPix2 *)this)->display_detect_pixel_format(0);
    display_create_offscreen_surface(1, 0x280, 0x1e0, 0x10);
    display_create_offscreen_surface(2, PF(this, int, 12496) * 2 + 0x280, PF(this, int, 12500) * 2 + 0x180, 0x10);
    return 1;
}
