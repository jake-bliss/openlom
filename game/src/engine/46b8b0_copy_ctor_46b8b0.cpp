extern "C" void *memcpy(void *, const void *, decltype(sizeof 0));
#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
extern int g_58312c;
extern char msg_out_of_memory[], g_5578f0[];
struct G3MEl {
    int d[12];
    G3MEl() __asm__("__ZN5G4CV4C1Ev");
    ~G3MEl() __asm__("__lom_thisret___Z11pool_sub_10v");
    static void *operator new[](__SIZE_TYPE__ n) { return eng_dbg_alloc(n, eng_dbg_file, 0x3fa, 0); }
    static void operator delete[](void *p) { if (p) eng_dbg_free(p, eng_dbg_file, 0x3f6, 0); }
};
struct G3MObj {
    int f0;
    G3MEl *arr;
    int f8; int  fc; int  f10; char lom_gap_0[4]; int  f14; char lom_gap_1[4]; int  f18; char lom_gap_2[4]; int  f1c; char lom_gap_3[4]; int  f20; char lom_gap_4[4]; int  f24; char lom_gap_5[4]; int  f28; int  f2c; int  f30; int  f34; int  f38; int  f3c; int  f40; int  f44;
    void f46b870() __asm__("__ZN7G3EInit18struct_init_46b870Ev");
    G3MObj *copy_ctor_46b8b0(int *p);
};
G3MObj *G3MObj::copy_ctor_46b8b0(int *p)
{
    g_58312c += 0x54;
    f46b870();
    lom_cst(8, &(f0),  (p[0]));
    f8 = p[1];
    int n = p[0x4b2];
    if (n >= 1 && n <= 0x64) {
        arr = new G3MEl[n];
        if (arr == 0) ((ResMgrB9 &)g_584ae8).f5047d0(msg_out_of_memory);
        else {
            f44 = p[(1216)];
            fc = p[0x4b2];
            for (int i = 0; i < fc; i++) arr[i] = ((G3MEl *)(p + 2))[i];
            f10 = lom_cld(8, &(p[(1212)]));
            lom_cst(8, &(f14),  (lom_cld(8, &(p[(1214)]))));
            f18 = lom_cld(8, &(p[(1204)]));
            lom_cst(8, &(f1c),  (lom_cld(8, &(p[(1206)]))));
            f20 = lom_cld(8, &(p[(1208)]));
            lom_cst(8, &(f24),  (lom_cld(8, &(p[(1210)]))));
            f28 = -1;
            f2c = -1;
            f34 = 0;
            f38 = -1;
            f3c = 0;
            f40 = 0;
            return this;
        }
    } else ((ResMgrB9 &)g_584ae8).f5047d0(g_5578f0);
    return this;
}
