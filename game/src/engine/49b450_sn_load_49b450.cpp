#include "../../include/lom/unit.h"
#include "../../include/lom/game/files/save_load.h"
#include "../../include/lom/types/c_g10fr.h"
#include "../../include/lom/direct.h"
#ifdef __LP64__
#include "../../include/lom/lp64.h"
extern int g_583718;
extern "C" __declspec(dllimport) void __stdcall OutputDebugStringA(const char *);
#ifdef __LP64__
#define LOM_QOUT(p) ((void **)(p))
#else
#define LOM_QOUT(p) ((int *)(p))
#endif
extern int __cdecl f547b90(const char *, const char *);
struct E2Ri {
    char p0[4];
    unsigned short w4, w6;
    char p8[0x1a - 8];
    unsigned short w1a;
};
#ifdef __LP64__
#include "../../include/lom/g6imp.h"
#define E2INFO(a) ((E2Ri *)(a)->e.raw)
#else
#define E2INFO(a) ((a)->info)
#endif
struct E2Rs3 : G10Fr {
#ifdef __LP64__
    G6ImpEnt e;
    char pc[16];
#else
    char p0[8];
    E2Ri *info;
    char pc[0x18 - 0xc];
#endif
    int sz;
};
struct E2Qm {
#ifdef __LP64__
    int f4f55d0(unsigned char *a, int b, void **out, int c) __asm__("__ZN5G10Qm13imp_pool_loadEliPPvi");
#else
    int f4f55d0(lom_iptr a, int b, int *out, int c);
#endif
};
extern E2Qm *g_5d1f6c;
struct E2Fl {
#ifdef __LP64__
    unsigned char *a;
    long b, c;
    unsigned d;
    int e;
#else
    int a, b, c, d, e;
#endif
    E2Fl(const char *p, int k, unsigned char *z, int y, int w) __asm__("__lom_thisret___ZN4E3Rd16file_read_4fe720EPKcjPcii");
    ~E2Fl() __asm__("__lom_thisret___ZN5G10Fi14free_if_4fe9c0Ev");
};
struct E2Sn {
    E2Rs3 *a0;
    char pd[0x110 - 4];
#ifdef __LP64__
    char lom_gap_0[12]; lom_iptr a110;
    int a114; int  a118;
#else
    int a110, a114, a118;
#endif
    void imp_free() __asm__("__ZN4G6Sn8imp_freeEv");
    int imp_load_palette() __asm__("__ZN4G6Sn16imp_load_paletteEv");
    void f49ae00(unsigned char *name, int *q) __asm__("__ZN4E2Im22imp_build_action_remapEPKcP4E2Ed");
    int sn_load(unsigned char *name, int *p2);
};
#ifdef __LP64__
extern "C" void lom_log(int, const char *, ...);
extern "C" char *getenv(const char *);
static int lom_sl_n;
static __attribute__((noinline)) void *lom_adv(void *b, unsigned long o) { return (char *)b + o; }
static __attribute__((noinline)) unsigned lom_u16(const void *b, unsigned long o) { return *(const unsigned short *)((const char *)b + o); }
#define E2U16(i, o) lom_u16(i, o)
static void lom_hx(const char *tag, const void *p, int n)
{
    if (!getenv("LOM_TRACE_LOC") || lom_sl_n > 40)
        return;
    char b[200];
    int k = 0;
    for (int i = 0; i < n && k < 190; i++) {
        unsigned char c = ((const unsigned char *)p)[i];
        b[k++] = "0123456789abcdef"[c >> 4];
        b[k++] = "0123456789abcdef"[c & 15];
        if ((i & 3) == 3)
            b[k++] = ' ';
    }
    b[k] = 0;
    lom_log(1, "trace_hx %s %s", tag, b);
}
#define LOM_SL(tag, ...) do { if (getenv("LOM_TRACE_LOC") && ++lom_sl_n <= 40) lom_log(1, "trace_sl2 n=%d " tag, lom_sl_n, ##__VA_ARGS__); } while (0)
#else
#define LOM_SL(tag, ...) do {} while (0)
#define E2U16(i, o) ((o) == 4 ? (i)->w4 : (o) == 6 ? (i)->w6 : (i)->w1a)
#endif
int E2Sn::sn_load(unsigned char *name, int *p2)
{
    LOM_SL("enter name=%s g5d=%p", name ? (const char *)name : "(null)", (void *)g_5d1f6c);
    if (name != 0) {
        if (f547b90((char *)name, (char *)this + (24)) == 0) {
            LOM_SL("same-name a0=%p", (void *)a0);
            return 1;
        }
        imp_free();
        if (g_5d1f6c != 0) {
            if (a0 != 0) {
                g_583718 -= a0->sz;
                a0->imp_record_free();
            }
            E2Fl fl((char *)name, 4, 0, 0, 4);
            LOM_SL("fl a=%p c=%ld", (void *)fl.a, (long)fl.c);
            if (fl.a == 0) {
                a0 = 0;
            } else if (g_5d1f6c->f4f55d0(fl.a, fl.c, LOM_QOUT(this), 0) != 0) {
                LOM_SL("f4f55d0 failed");
                a0 = 0;
                eng_dbg_free(fl.a, eng_dbg_file, 0x3f6, 0);
            } else {
                LOM_SL("loaded a0=%p", (void *)a0);
#ifdef __LP64__
                {
                    const char *rb = (const char *)lom_adv(fl.a, 0);
                    lom_hx("raw0-40", rb, 0x40);
                    unsigned gt = *(const unsigned *)lom_adv((void *)rb, 0x1c);
                    LOM_SL("raw ngrp=%u gtab=%u", (unsigned)*(const unsigned short *)lom_adv((void *)rb, 0x1a), gt);
                    if (gt < (unsigned)fl.c)
                        lom_hx("raw-grp0,1", lom_adv((void *)rb, gt), 0x20);
                    const char *ab = (const char *)lom_adv((void *)a0, 0);
                    lom_hx("a0-0x30", ab, 0x30);
                    const char *inf = *(const char **)lom_adv((void *)ab, 0x10);
                    lom_hx("info-0x30", inf, 0x30);
                    LOM_SL("info=%p info-base=%ld ngrp@info1a=%u grps=%p", (void *)inf, (long)(inf - rb), (unsigned)*(const unsigned short *)lom_adv((void *)inf, 0x1a), *(void **)lom_adv((void *)inf, 0x20));
                    const char *grp = *(const char **)lom_adv((void *)inf, 0x20);
                    if (grp)
                        lom_hx("nat-grp0", grp, 0x20);
                }
#endif
                g_583718 += a0->sz;
                E2Ri *info = E2INFO(a0);
                if (info != 0) {
                    int h = E2U16(info, 6);
                    int w = E2U16(info, 4);
                    g_res.gfx_fit_surface(3, w, h, 8);
                }
                strcpy((char *)this + (24), (char *)name);
                if (p2 != 0) {
#ifdef __LP64__
                    a110 = *(lom_iptr *)p2;
                    a114 = p2[(2)];
                    a118 = p2[(3)];
#else
                    a110 = p2[0];
                    a114 = p2[1];
                    a118 = p2[2];
#endif
                }
                if (a114 != 0)
                    f49ae00(name, (int *)&a110);
                if (a0 != 0 && E2INFO(a0) != 0 && E2U16(E2INFO(a0), 0x1a) >= 1) {
                    imp_load_palette();
                    return 1;
                }
                LOM_SL("no seq a0=%p info=%p w1a=%d", (void *)a0, a0 ? (void *)E2INFO(a0) : (void *)0, a0 && E2INFO(a0) ? (int)E2INFO(a0)->w1a : -1);
                OutputDebugStringA("no sequence set data\r\n");
            }
        }
    }
    return 0;
}
#else
extern int g_583718;
extern "C" __declspec(dllimport) void __stdcall OutputDebugStringA(const char *);
extern int __cdecl f547b90(const char *, const char *);
struct E2Ri {
    char p0[4];
    unsigned short w4, w6;
    char p8[0x1a - 8];
    unsigned short w1a;
};
struct E2Rs3 {
    char p0[8];
    E2Ri *info;
    char pc[0x18 - 0xc];
    int sz;
    void f4f5800();
};
struct E2Qm {
    int f4f55d0(int a, int b, int *out, int c);
};
extern E2Qm *g_5d1f6c;
struct E2Gr {
    int gfx_fit_surface(int idx, int a, int b, int c);
};
struct E2Fl {
    int a, b, c, d, e;
    E2Fl(const char *p, int k, int z, int y, int w);
    ~E2Fl();
};
struct E2Sn {
    E2Rs3 *a0;
    char pd[0x110 - 4];
    int a110, a114, a118;
    void imp_free();
    int imp_load_palette();
    void f49ae00(unsigned char *name, int *q);
    int sn_load(unsigned char *name, int *p2);
};
int E2Sn::sn_load(unsigned char *name, int *p2)
{
    if (name != 0) {
        if (f547b90((char *)name, (char *)this + 0xc) == 0)
            return 1;
        imp_free();
        if (g_5d1f6c != 0) {
            if (a0 != 0) {
                g_583718 -= a0->sz;
                a0->f4f5800();
            }
            E2Fl fl((char *)name, 4, 0, 0, 4);
            if (fl.a == 0) {
                a0 = 0;
            } else if (g_5d1f6c->f4f55d0(fl.a, fl.c, (int *)this, 0) != 0) {
                a0 = 0;
                eng_dbg_free((void *)fl.a, eng_dbg_file, 0x3f6, 0);
            } else {
                g_583718 += a0->sz;
                E2Ri *info = a0->info;
                if (info != 0) {
                    int h = info->w6;
                    int w = info->w4;
                    ((E2Gr *)&g_res)->gfx_fit_surface(3, w, h, 8);
                }
                strcpy((char *)this + 0xc, (char *)name);
                if (p2 != 0) {
                    a110 = p2[0];
                    a114 = p2[1];
                    a118 = p2[2];
                }
                if (a114 != 0)
                    f49ae00(name, &a110);
                if (a0 != 0 && a0->info != 0 && a0->info->w1a >= 1) {
                    imp_load_palette();
                    return 1;
                }
                OutputDebugStringA("no sequence set data\r\n");
            }
        }
    }
    return 0;
}
#endif
