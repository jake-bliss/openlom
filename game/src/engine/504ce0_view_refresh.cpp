#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#ifdef __LP64__
#define SurfArg void *
#else
#define SurfArg int
#endif
extern int surface_memory_bytes;
extern int g_586798;
struct __attribute__((aligned(8))) E4Lk {
#if 0
    long ok;
    int p04;
    int mode;
    char p0c[0x30 - 0x10];
#else
    int ok;
    char lom_gap_0[4]; int p04;
    char lom_gap_1[4]; int mode;
    char lom_gap_2[4]; char p0c[0x20 - 0xc];
#endif
    E4Lk *f4950c0(SurfArg surf) __asm__("__ZN4G6PlC1EP5G6Dds");
    void surface_free() __asm__("__ZN4G6Pl12surface_freeEv");
    void f497270(int a, int b, int c, int d, int e) __asm__("__ZN4D1Fr9fill_rectEiijit");
    E4Lk(SurfArg surf) { f4950c0(surf); }
    ~E4Lk();
char lom_gap_3[20]; };
inline E4Lk::~E4Lk()
{
    surface_memory_bytes -= 0x20;
    surface_free();
}
struct E4Sl {
    void sprite_zorder_draw_all(int v) __asm__("__ZN5G7ZSl22sprite_zorder_draw_allEi");
};
extern Map g_5ae958;
struct E4Com2 {
    virtual int __stdcall m0() = 0;
    virtual int __stdcall m1() = 0;
    virtual int __stdcall m2() = 0;
    virtual int __stdcall m3() = 0;
    virtual int __stdcall m4() = 0;
    virtual int __stdcall m5() = 0;
    virtual int __stdcall m6() = 0;
    virtual int __stdcall m7(int, int, SurfArg, int, int) = 0;
};
struct E4Sc {
    char p000[0x680];
#ifdef __LP64__
    char lom_gap_0[224]; SurfArg f680;
    E4Com2 *f684;
    SurfArg f688;
    SurfArg f68c;
    char p690[0x2bec - 0x6a0];
#else
    int f680;
    E4Com2 *f684;
    int f688;
    int f68c;
    char p690[0x2bec - 0x690];
#endif
    char lom_gap_1[540]; int f2bec;
    char p2bf0[0x2dfc - 0x2bf0];
    int f2dfc;
    char p2e00[0x22ff4 - 0x2e00];
    char lom_gap_2[92]; int f22ff4;
    char p22ff8[0x232a4 - 0x22ff8];
    char lom_gap_3[572]; int sel;
    char p232a8[0x23590 - 0x232a8];
    int kind0;
    char p23594[0x29e70 - 0x23594];
    char lom_gap_4[11476]; E4Sl sl;
    char p29e71[0x29ecc - 0x29e71];
    char lom_gap_5[76]; int f29ecc;
    char lom_gap_6[4]; int f29ed0;
    char lom_gap_7[4]; char p29ed4[0x29edc - 0x29ed4];
    char lom_gap_8[4]; int f29edc;
    int f46a050(int v) __asm__("__ZN5G3JDd25surface_lock_clear_46a050Ei");
    void f504b20() __asm__("__ZN5G10Pa11post_504b20Ev");
    void f5007e0(int v) __asm__("__ZN4E3Wd14win_redraw_allEi");
    void display_present_back_buffer() __asm__("__ZN6G4CGfx27display_present_back_bufferEv");
    int view_refresh(int a, int b);
};
int E4Sc::view_refresh(int a, int b)
{
    int y = 0;
    if (f22ff4 == 0)
        return 1;
    if (f680 == 0)
        return 1;
    if (f68c == 0)
        return 1;
    switch (*(int *)((char *)&kind0 + sel * 0x400)) {
    case 8:
        f504b20();
        break;
    case 2:
    case 3:
    case 5:
    case 6:
        if (f2dfc != 0 && b == 0) {
            f46a050(0);
            return 0;
        }
        if (f29edc != 0) {
            int r = f46a050(b);
            if (r == 0)
                return r;
            sl.sprite_zorder_draw_all(1);
        } else {
            E4Lk lk(f688);
            lk.f497270(0, 0, 0x27f, 0x1df, 0);
        }
        break;
    case 0: {
        E4Lk lk(f688);
        lk.f497270(0, 0, 0x27f, 0x1df, 0);
    } break;
    }
    f5007e0(1);
    if (a != 0)
        display_present_back_buffer();
    if (g_586798 != 0 && f2bec == -1) {
        int hx = f29ecc >> 1;
        int hy = f29ed0 >> 1;
        if (0 < f29ed0) {
            do {
                int x = 0;
                if (0 < f29ecc) {
                    do {
                        g_5ae958.view_draw_tile_outline(x, y, (x == hx && y == hy) ? 100 : 255);
                        x++;
                    } while (x < f29ecc);
                }
                y++;
            } while (y < f29ed0);
        }
        f684->m7(0, 0, f688, 0, 0);
    }
    return 1;
}
