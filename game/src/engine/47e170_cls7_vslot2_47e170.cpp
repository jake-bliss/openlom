#include "../../include/lom/unit.h"
#include "../../include/lom/types/c_T4b05e0.h"
struct S47e170 : T4b05e0 {
};
extern int map_view_mode;
struct T47e170 {
    virtual void vp_();
    char p0[0x10];
    char lom_gap_0[16]; int f14; char lom_gap_1[4]; int  f18;
    char lom_gap_2[4]; char p1[0x30 - 0x1c];
    char lom_gap_3[20]; unsigned flags;
    char lom_gap_4[4]; char p2[0x88 - 0x34];
    char lom_gap_5[28]; S47e170 s88;
    int base(int a, int b) __asm__("__ZN7Holder66vslot2Eii");
};
struct Cls7 : T47e170 {
    virtual int vslot2(int a, int b);
};
int Cls7::vslot2(int a, int b)
{
    if (map_view_mode != 2 && (flags & 0x12) == 0)
        return 0;
    if (s88.cls7_helper_4b05e0(a, b, f14, f18))
        return 1;
    if (flags & 2)
        return 0;
    return base(a, b);
}

__asm__(".weak_definition __ZTV4Cls7");
