#include "../../include/lom/unit.h"
struct S47e2b0 {
    int k(int *o, int a, int b) __asm__("__ZN4Self24mount_sprites_union_rectEP2R4ii");
};
struct T47e2b0 {
    virtual void vp_();
    char p0[0x10];
    char lom_gap_0[16]; int f14; char lom_gap_1[4]; int  f18;
    char lom_gap_2[4]; char q[0x88 - 0x1c];
    char lom_gap_3[52]; S47e2b0 s88;
    int base(int *r) __asm__("__ZN7Holder67vslot18EPi");
};
struct Cls7 : T47e2b0 {
    virtual int vslot18(int *r);
};
int Cls7::vslot18(int *r)
{
    if (!base(r))
        return 0;
    int o[4];
    if (s88.k(o, f14, f18)) {
        r[0] = (r[0] < o[0]) ? r[0] : o[0];
        r[1] = (r[1] < o[1]) ? r[1] : o[1];
        r[2] = (r[2] >= o[2]) ? r[2] : o[2];
        r[3] = (r[3] >= o[3]) ? r[3] : o[3];
    }
    return 1;
}

__asm__(".weak_definition __ZTV4Cls7");
