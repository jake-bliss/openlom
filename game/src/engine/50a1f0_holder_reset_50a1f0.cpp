#include "../../include/lom/unit.h"
struct G11HA {
    char p[0x64];
    void f49f200() __asm__("__ZN5G7Att7f49f200Ev");
};
struct __attribute__((aligned(8))) G11HB {
    char p[8];
    void f4bee50(int v) __asm__("__ZN4G8Bs7f4bee50Ei");
char lom_gap_0[8]; };
extern int spell_count;
struct __attribute__((aligned(8))) G11Hd {
    int f0; int  f4; int  f8; int  fc; int  f10; int  f14;
    G11HA a;
    G11HB b;
    int f84;
    void f50a4b0() __asm__("__ZN5G11Hd23treaty_release_promisesEv");
    void holder_reset_50a1f0();
};
void G11Hd::holder_reset_50a1f0()
{
    b.f4bee50(spell_count);
    f50a4b0();
    fc = -1;
    f10 = -1;
    f14 = 0;
    a.f49f200();
}
