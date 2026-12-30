#include "../../include/lom/unit.h"
#include "../../include/lom/types/c_self4b0860.h"
#include "../../include/lom/types/c_g6sw.h"
struct G6SwI : G6Sw {
    int *sw_rect(int *, int, int) __asm__("__ZN4I5Sw7sw_rectEPiii");
};
extern int map_view_mode;
struct T47e1e0 {
    virtual void vp_();
    char p0[0x8];
    char lom_gap_0[8]; int f0c; char lom_gap_1[4]; int  f10;
    char lom_gap_2[4]; char p1[0x30 - 0x14];
    char lom_gap_3[28]; unsigned flags;
    char lom_gap_4[4]; char p2[0x88 - 0x34];
    char lom_gap_5[28]; Self s88;
    char q[0xb8 - 0x8c];
    char lom_gap_6[51]; G6SwI *b8;
    int fbc;
    int base(int *r) __asm__("__ZN7Holder66vslot3EPi");
};
struct Cls7 : T47e1e0 {
    virtual int vslot3(int *r);
};
int Cls7::vslot3(int *r)
{
    if (map_view_mode != 2 && (flags & 0x32) == 0)
        return 0;
    if (s88.cls7_helper_4b0860(r, f0c, f10))
        return 1;
    if (b8 != 0) {
        int o[4];
        b8->sw_rect(o, f0c, f10 + fbc);
        if (o[2] >= r[0] && o[3] >= (LOM_UNSHIFTED("src/eng/47e1e0_cls7_vslot3_47e1e0.cpp:33: []: object of unknown layout"), r[1]) && o[0] <= (LOM_UNSHIFTED("src/eng/47e1e0_cls7_vslot3_47e1e0.cpp:33: []: object of unknown layout"), r[2]) && o[1] <= (LOM_UNSHIFTED("src/eng/47e1e0_cls7_vslot3_47e1e0.cpp:33: []: object of unknown layout"), r[3]))
            return 1;
    }
    if (flags & 2)
        return 0;
    return base(r);
}

__asm__(".weak_definition __ZTV4Cls7");
