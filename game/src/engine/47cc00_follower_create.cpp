#include "../../include/lom/unit.h"
struct VO {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    char p[0x44 - 4];
    char lom_gap_0[64]; int f44; char lom_gap_1[4]; int  f48; char lom_gap_2[4]; int  f4c;
    char q[0x64 - 0x50];
    int f64; int  f68; int  f6c; int  f70;
};
VO *__cdecl f47cbd0() __asm__("__Z19follower_pool_allocv");
VO *__cdecl follower_create(int a1, int a2, int a3, int a4, int a5, int a6, int a7)
{LOM_UNSHIFTED("src/eng/411ba0_army_tu_411ba0.cpp: view parted flow: V:__Z15follower_createiiiiiii:p:12865@src/eng/47cc00_follower_create.cpp + 0x0 as T:A6@src/eng/41a7d0_army_vslot6_41a7d0.cpp");
    VO *p = f47cbd0();
    lom_cst(8, &(p->f44),  (a1));
    p->f4c = a3;
    lom_cst(8, &(p->f48),  (a2));
    p->f6c = a6;
    p->f64 = a4;
    p->f70 = a7;
    p->f68 = a5;
    p->v11();
    return p;
}
