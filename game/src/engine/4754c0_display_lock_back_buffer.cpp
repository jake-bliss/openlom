#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/ui_sound.h"
#include "../../include/lom/lp64.h"
#if 0
#define G4C_BB (surf[1])
#define G4C_RB (surf[2])
#else
#define G4C_BB PF(this, G4CSurf *, 0x688)
#define G4C_RB PF(this, G4CSurf *, 0x68c)
#endif
#ifdef __LP64__
#define G4C_IP lom_iptr
struct G4CSd {
    char p00[0x28];
    unsigned lo, hi;
};
#define G4C_PIXAT(d) ((lom_iptr)(((unsigned long)((G4CSd *)(d))->hi << 32) | ((G4CSd *)(d))->lo))
#else
#define G4C_IP int
#define G4C_PIXAT(d) *(int *)(G4C_DS + 0x24)
#endif
#ifdef __LP64__
#define G4C_RI int ri = (int)(G4C_BB != 0);
#define G4C_DS ((char *)this + ri * 0x6c + 0x6e4)
#else
#define G4C_RI
#define G4C_DS ((char *)this + 0x750)
#endif
G4CStat *G4CGfx::display_lock_back_buffer()
{
    int ri = (int)(PF(this, G4CSurf *, 1904) != 0);
    static G4CStat s;
    if (ddraw_check_result(PF(this, G4CSurf *, 1904)->lock(0, ((char *)this + ri * 0x6c + (2016)), 1, 0), "DDSURFACE[BACKBUFFER]->Lock(NULL,&SURFDESC[BACKBUFFER],DDLOCK_SURFACEMEMORYPTR|DDLOCK_WAIT ,NULL)") == 0)
        return 0;
    s.b = *(int *)(((char *)this + ri * 0x6c + (2016)) + 0xc);
    s.c = *(int *)(((char *)this + ri * 0x6c + (2016)) + 0x8);
    s.d = *(int *)(((char *)this + ri * 0x6c + (2016)) + 0x10);
    s.a = ((lom_iptr)(((unsigned long)((G4CSd *)(((char *)this + ri * 0x6c + (2016))))->hi << 32) | ((G4CSd *)(((char *)this + ri * 0x6c + (2016))))->lo));
    s.g = (lom_iptr)PF(this, G4CSurf *, 1904);
    s.f = 0xc;
    s.e = 0;
    return &s;
}
