#include "../../include/lom/unit.h"
struct __attribute__((aligned(8))) G3GQ {
    int lo; char lom_gap_0[4]; int  hi;
};
struct __attribute__((aligned(8))) G3GObj {
    char p[0x104];
    char lom_gap_0[84]; G3GQ f104;
};
struct __attribute__((aligned(8))) G3GTask {
    int pad0; char lom_gap_0[4]; int  pad1;
    char lom_gap_1[4]; int f8;
    char p0c[0x24 - 0xc];
    char lom_gap_2[8]; unsigned f24;
    G3GObj *f521e00() __asm__("__ZN5G11Id20unit_type_get_recordEv");
    int f522080(G3GObj *, int, int) __asm__("__ZN4D2Pq13ev_pop_522080EP4D2Poii");
    int go(int a, int b);
};
#ifdef __LP64__
#include "../../include/lom/uslot.h"
#define G3G_F8 (*lom_uword(this, 0x08))
#define G3G_F24 (*(unsigned *)lom_uword(this, 0x24))
#else
#define G3G_F8 f8
#define G3G_F24 f24
#endif
int G3GTask::go(int a, int b)
{
    if ((G3G_F24 & 8) != 0) {
        G3G_F24 = G3G_F24 & 0xfffffff7;
        G3GObj *o = f521e00();
        if (o == 0)
            return G3G_F8 = 1;
        G3GQ v = o->f104;
        if ((char)v.lo != 6 || (v.lo & 0x100) != 0)
            return G3G_F8 = 1;
        return f522080(o, a, b);
    }
    return G3G_F8;
}
