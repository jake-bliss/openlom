#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/lp64.h"
struct G11Nd {
    char p[0x14];
    char lom_gap_0[20]; G11Nd *next;
    int f509fc0(void *fp) __asm__("__ZN5G11Qw13promise_writeEPv");
};
struct G11HA {
    char p[0x64];
    void player_intel_write(void *fp) __asm__("__ZN5G7Att18player_intel_writeEPv");
};
struct __attribute__((aligned(8))) G11HB {
    char p[8];
    void bitset_write(void *fp) __asm__("__ZN4G8Bs12bitset_writeEPv");
char lom_gap_0[8]; };
struct G11Hd {
    int f0; int  f4; int  f8; int  fc; int  f10; int  f14;
    G11HA a;
    G11HB b;
    G11Nd *list;
    int treaty_save(void *fp);
};
int G11Hd::treaty_save(void *fp)
{
    int n;
    eng_fwrite(&f0, 4, 1, fp);
    eng_fwrite(&f4, 4, 1, fp);
    eng_fwrite(&f8, 4, 1, fp);
    G11Nd *x = list;
    n = 0;
    for (; x != 0; x = x->next)
        n++;
    eng_fwrite(&n, 4, 1, fp);
    for (x = list; x != 0; x = x->next)
        x->f509fc0(fp);
    a.player_intel_write(fp);
    b.bitset_write(fp);
    eng_fwrite(&fc, 4, 1, fp);
    eng_fwrite(&f14, 4, 1, fp);
    return 1;
}
