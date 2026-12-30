#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#ifdef __LP64__
extern "C" void lom_dbg_tn(const char *, long, long, long, long);
#endif
struct G11Nd {
    char p[0x14];
    char lom_gap_0[20]; G11Nd *next;
    int f509f50(void *fp) __asm__("__ZN4G11Q12promise_readEPv");
};
struct G11Pl {
    G11Nd *head;
    G11Nd *f50bfe0() __asm__("__ZN8G11PPool22node_pool_alloc_50bfe0Ev");
};
extern G11Pl g_5d2cbc;
extern int g_5aa12c;
struct __attribute__((packed, aligned(4))) G11HA {
    char p[0x64];
    void player_intel_read(void *fp) __asm__("__ZN5G7Att17player_intel_readEPv");
};
struct G11HB {
#ifdef __LP64__
    alignas(8) char p[16];
#else
    char p[8];
#endif
    void bitset_read(void *fp) __asm__("__ZN4G8Bs11bitset_readEPv");
};
struct G11Hd {
    int f0; int  f4; int  f8; int  fc; int  f10; int  f14;
    G11HA a;
    G11HB b;
    G11Nd *list;
    void f50a4b0() __asm__("__ZN5G11Hd23treaty_release_promisesEv");
    int treaty_load(void *fp);
};
int G11Hd::treaty_load(void *fp)
{
    int n;
    char dummy[4];
    f50a4b0();
    eng_fread(&f0, 4, 1, fp);
    eng_fread(&f4, 4, 1, fp);
    eng_fread(&f8, 4, 1, fp);
    if (g_5aa12c < 0x6b)
        eng_fread(dummy, 4, 1, fp);
    eng_fread(&n, 4, 1, fp);
    while (n != 0) {
        n--;
        G11Nd *x = g_5d2cbc.f50bfe0();
        if (x == 0)
            return 0;
        x->f509f50(fp);
        x->next = list;
        list = x;
    }
    if (g_5aa12c >= 0x4e) {
        a.player_intel_read(fp);
#ifdef __LP64__
        lom_dbg_tn("r", (long)this, *(long *)((char *)&b), *(long *)((char *)&b + (16)), (long)((char *)&b - (char *)this));
#endif
        b.bitset_read(fp);
    }
    if (g_5aa12c >= 0x5b)
        eng_fread(&fc, 4, 1, fp);
    if (g_5aa12c >= 0x6b) {
        eng_fread(&f14, 4, 1, fp);
        return 1;
    }
    f14 = 10;
    return 1;
}
