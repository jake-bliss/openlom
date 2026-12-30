#include "../../include/lom/unit.h"
extern int g_5d2d60;
struct B50c0b0 {
    ~B50c0b0(); virtual void scalar_dtor_slot(unsigned);
    virtual void v1();
    B50c0b0() __asm__("__ZN7Holder6C2Ev");
    int f04;
    char lom_gap_0[4]; char p08[0x44 - 0x08];
    char lom_gap_1[60]; char f44;
    char p45[3];
    char lom_gap_2[4]; int f48;
    char lom_gap_3[4]; char f4c; char  f4d;
    short f4e;
    char lom_gap_4[4]; int f50; char lom_gap_5[4]; int  f54; char lom_gap_6[4]; int  f58; char lom_gap_7[4]; int  f5c;
};
struct tsprite_ctor : B50c0b0 {
    tsprite_ctor();
    virtual void v1();
};
tsprite_ctor::tsprite_ctor()
{
    g_5d2d60 += 0x60;
    lom_cst(8, &(f58),  (0));
    lom_cst(8, &(f48),  (0));
    f44 = 0;
    f4e = 0;
    lom_cst(8, &(f50),  (0));
    f5c = f54 = -1;
    lom_cst(8, &(f04),  (1));
    f4c = -1;
    f4d = 1;
}
