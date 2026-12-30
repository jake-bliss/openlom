#include "../../include/lom/unit.h"
static const int lom_cv0[] = {0,4,8,12,16,20,24,28,32,36,40,44,48,52,56,60,112,116,3368};
static const int lom_cs0[] = {0,4,8,12,16,20,24,28,32,36,40,44,48,52,56,60,64,68,72};
#include "../../include/lom/game/net/turn_sync.h"
#ifdef __LP64__
#define VER (*(int *)&g_5aa12c)
#ifdef __LP64__
extern "C" const int lom_tn_off[5];
#define TN_HOLD lom_tn_off[0]
#define TN_HSTRIDE lom_tn_off[1]
#define TN_D lom_tn_off[2]
#define TN_SUB lom_tn_off[3]
#define TN_Q lom_tn_off[4]
#endif
struct D4Hd {
    char p[0x88];
    void f50a230(void *fp) __asm__("__ZN5G11Hd11treaty_loadEPv");
};
struct D4Sv {
    void f462fd0(void *fp) __asm__("__ZN8G3CIntRd19save_load_int_fieldEPv");
};
struct D4Sw {
    void f51c790(void *fp) __asm__("__ZN4D2Ld16ai_load_strategyEPv");
};
struct D4Nd {
    int w[LOM_SZ(9, 10)];
    D4Nd() __asm__("__lom_thisret___ZN4G11Z14clear20_50b770Ev");
    void f50b780(void *fp) __asm__("__ZN5G11Q818history_event_loadEPv");
    static void *operator new(__SIZE_TYPE__ n) { return eng_dbg_alloc(n, eng_dbg_file, 0x3ef, 0); }
    static void operator delete(void *p) { if (p) eng_dbg_free(p, eng_dbg_file, 0x3eb, 0); }
};
struct D4Tn : G8Tn {
    int player_load(void *fp);
};

int D4Tn::player_load(void *fp)
{
    int cnt;
    player_free_historic_events();
#ifdef __LP64__
    f5397f0((char *)this + (0x15a8 + TN_D), 4, 1, fp);
    f5397f0((char *)this + (0x15ac + TN_D), 4, 1, fp);
    f5397f0((char *)this + (0x15b0 + TN_D), 4, 1, fp);
#else
    f5397f0(&G2C(int, 0x15a8), 4, 1, fp);
    f5397f0(&G2C(int, 0x15ac), 4, 1, fp);
    f5397f0(&G2C(int, 0x15b0), 4, 1, fp);
#endif
    f5397f0(&cnt, 4, 1, fp);
    while (cnt != 0) {
        D4Nd *n = new D4Nd;
        if (n == 0)
            return 0;
        n->f50b780(fp);
#ifdef __LP64__
        *(void **)((char *)n + 32) = G2C(void *, 3432);
#else
        n->w[8] = G2C(int, 0xd24);
#endif
        cnt--;
        G2C(D4Nd *, 3432) = n;
    }
#ifdef __LP64__
    for (int i = 0; i < 16; i++)
        ((D4Hd *)((char *)this + TN_HOLD + i * TN_HSTRIDE))->f50a230(fp);
    ((D4Sv *)((char *)this + (0x15e0 + TN_D)))->f462fd0(fp);
    ((D4Sw *)((char *)this + TN_SUB))->f51c790(fp);
#else
    D4Hd *h = (D4Hd *)((char *)this + 0xd28);
    for (int i = 16; i != 0; i--, h++)
        h->f50a230(fp);
    ((D4Sv *)((char *)this + 0x15e0))->f462fd0(fp);
    ((D4Sw *)((char *)this + 0x1c64))->f51c790(fp);
#endif
    if (VER >= 0x39) {
#ifdef __LP64__
        int *q = (int *)((char *)this + TN_Q);
#else
        int *q = (int *)((char *)this + 0xcfc);
#endif
        int k = 5;
        do {
            f5397f0((LOM_UNSHIFTED("src/eng/4bcbd0_player_load.cpp:87: +: object of unknown layout"), (char *)q - 0x14), 4, 1, fp);
            f5397f0(q, 4, 1, fp);
            f5397f0((LOM_UNSHIFTED("src/eng/4bcbd0_player_load.cpp:89: +: object of unknown layout"), (char *)q + 0x14), 4, 1, fp);
            q++;
            k--;
        } while (k != 0);
        if (VER >= 0x44) {
            f5397f0((char *)this + (120), 4, 1, fp);
        }
        ((G8Bs *)((char *)this + (104)))->bitset_read(fp);
    }
    if (VER >= 0x4c) {
        f5397f0((char *)this + (128), 0x1f, 1, fp);
    }
    if (VER >= 0x56) {
#ifdef __LP64__
        f5397f0((char *)this + (0x15d8 + TN_D), 4, 1, fp);
#else
        f5397f0((char *)this + 0x15d8, 4, 1, fp);
#endif
    }
    if (VER >= 0x68) {
#ifdef __LP64__
        f5397f0((char *)this + (164), 0xc80, 1, fp);
#else
        f5397f0((char *)this + 0x68, 0xc80, 1, fp);
#endif
    }
    if (VER >= 0x6e) {
#ifdef __LP64__
        f5397f0((char *)this + (0x15b4 + TN_D), 4, 1, fp);
        f5397f0((char *)this + (0x15b8 + TN_D), 4, 1, fp);
#else
        f5397f0((char *)this + 0x15b4, 4, 1, fp);
        f5397f0((char *)this + 0x15b8, 4, 1, fp);
#endif
    }
    if (VER >= 0x6f) {
        f5397f0((char *)this + (124), 4, 1, fp);
    }
#ifdef __LP64__
    G2C(unsigned, 0x15d8 + TN_D) |= 0x40;
#else
    G2C(unsigned, 0x15d8) |= 0x40;
#endif
    return 1;
}
#else
#define VER (*(int *)&g_5aa12c)
struct D4Hd {
    char p[0x88];
    void f50a230(void *fp);
};
struct D4Sv {
    void f462fd0(void *fp);
};
struct D4Sw {
    void f51c790(void *fp);
};
struct D4Nd {
    int w[9];
    D4Nd();
    void f50b780(void *fp);
    static void *operator new(__SIZE_TYPE__ n) { return eng_dbg_alloc(n, eng_dbg_file, 0x3ef, 0); }
    static void operator delete(void *p) { if (p) eng_dbg_free(p, eng_dbg_file, 0x3eb, 0); }
};
struct D4Tn : G8Tn {
    int player_load(void *fp);
};

int D4Tn::player_load(void *fp)
{
    int cnt;
    player_free_historic_events();
    f5397f0(&G2C(int, 0x15a8), 4, 1, fp);
    f5397f0(&G2C(int, 0x15ac), 4, 1, fp);
    f5397f0(&G2C(int, 0x15b0), 4, 1, fp);
    f5397f0(&cnt, 4, 1, fp);
    while (cnt != 0) {
        D4Nd *n = new D4Nd;
        if (n == 0)
            return 0;
        n->f50b780(fp);
        n->w[8] = G2C(int, 0xd24);
        cnt--;
        G2C(D4Nd *, 0xd24) = n;
    }
    D4Hd *h = (D4Hd *)((char *)this + 0xd28);
    for (int i = 16; i != 0; i--, h++)
        h->f50a230(fp);
    ((D4Sv *)((char *)this + 0x15e0))->f462fd0(fp);
    ((D4Sw *)((char *)this + 0x1c64))->f51c790(fp);
    if (VER >= 0x39) {
        int *q = (int *)((char *)this + 0xcfc);
        int k = 5;
        do {
            f5397f0((char *)q - 0x14, 4, 1, fp);
            f5397f0(q, 4, 1, fp);
            f5397f0((char *)q + 0x14, 4, 1, fp);
            q++;
            k--;
        } while (k != 0);
        if (VER >= 0x44)
            f5397f0((char *)this + 0x3c, 4, 1, fp);
        ((G8Bs *)((char *)this + 0x34))->bitset_read(fp);
    }
    if (VER >= 0x4c)
        f5397f0((char *)this + 0x44, 0x1f, 1, fp);
    if (VER >= 0x56)
        f5397f0((char *)this + 0x15d8, 4, 1, fp);
    if (VER >= 0x68)
        f5397f0((char *)this + 0x68, 0xc80, 1, fp);
    if (VER >= 0x6e) {
        f5397f0((char *)this + 0x15b4, 4, 1, fp);
        f5397f0((char *)this + 0x15b8, 4, 1, fp);
    }
    if (VER >= 0x6f)
        f5397f0((char *)this + 0x40, 4, 1, fp);
    G2C(unsigned, 0x15d8) |= 0x40;
    return 1;
}
#endif
