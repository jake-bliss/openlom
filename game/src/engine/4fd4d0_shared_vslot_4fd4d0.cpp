#include "../../include/lom/unit.h"
#include "../../include/lom/types/c_g4cclip.h"
#include "../../include/lom/types/c_g6sw.h"
struct Dc4fd4d0 : G4CClip {};
struct K4fd4d0 : G6Sw {};
struct T4fd4d0 {
    virtual void vp_();
    char p[0x8];
    char lom_gap_0[8]; int f0c; char lom_gap_1[4]; int  f10; char lom_gap_2[4]; int  f14; char lom_gap_3[4]; int  f18;
    char lom_gap_4[4]; char p1c[0x2c - 0x1c];
    char lom_gap_5[16]; K4fd4d0 *f2c;
    char p30[4];
    char lom_gap_6[4]; unsigned char f34;
};
struct Dc : Dc4fd4d0 {
};
struct Holder6 : T4fd4d0 {
    virtual void vslot17(Dc *dc);
};
void Holder6::vslot17(Dc *dc)
{
    Rect4 tmp;
    if (f2c != 0 && ((f34 & 2) || f14 != f0c || f18 != f10))
        dc->dirty_region_add_rect(*f2c->sw_rect(&tmp, f0c, f10));
}

__asm__(".weak_definition __ZTV7Holder6");
