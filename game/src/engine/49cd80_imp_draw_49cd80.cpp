#define LOM_VIEW_core_containers_sweep_780 p -> i
#define LOM_VIEW_core_containers_sweep_785 p -> i
#define LOM_VIEW_core_containers_sweep_822 p -> i
#define LOM_VIEW_core_containers_sweep_872 v . i
#define LOM_VIEW_core_containers_sweep_907 s [ n ] . tag = t
#define LOM_VIEW_core_containers_sweep_908 s [ n ] . i = p
#define LOM_VIEW_core_containers_sweep_943 p -> i
#include "../../include/lom/unit.h"
#ifdef __LP64__
#define g_583734 lom_hdr_g583734
#define g_584ae8 lom_hdr_g584ae8
#include "../../include/lom/game/core/containers_sweep.h"
#include "../../include/lom/lp64.h"
#undef g_583734
#undef g_584ae8
#ifndef PF
#define PF(p, T, o) (*(T *)((char *)(p) + LOM_PFOFF(p, T, o)))
#endif
#define E2FL PF(this, unsigned char, 0x2c)
#define E2FR PF(this, G6Fr *, 0x1c)
#define E2SRC ((int *)PF(this, G6Ho *, 0x3c))
#define E2SRCH ((void *)PF(this, G6Ho *, 0x3c)->h)
#define E2K0 PF(this, int, 0x30)
extern "C" int lom_sn_a120(const void *);
#define E2V120 lom_sn_a120(PF(this, void *, 0x3c))
#define E2FRH PF(this, G6Fr *, 0x1c)->h
#define E2FRW PF(this, G6Fr *, 0x1c)->w
#define E2PIX(s) (s).a0
#define E2H(c) (c)->h
#define E2X10(s) (s).x10
#define E2ADDR(s) ((int *)&(s).a0)
#else
#define E2FL t[0x2c]
#define E2FR (*(int *)(t + 0x1c))
#define E2SRC (*(int **)(t + 0x3c))
#define E2SRCH (**(int **)(t + 0x3c))
#define E2K0 (*(int *)(t + 0x30))
#define E2V120 (*(int *)(*(int *)(t + 0x3c) + 0x120))
#define E2FRH (*(unsigned short *)(*(int *)(t + 0x1c) + 4))
#define E2FRW (*(unsigned short *)(*(int *)(t + 0x1c) + 2))
#define E2PIX(s) (s).a[0]
#define E2H(c) (c)->a[2]
#define E2X10(s) (s).a[4]
#define E2ADDR(s) (s).a
#endif
#define E2G48 surface_memory_bytes
#define E2G4C g_58364c
extern int surface_memory_bytes;
extern int g_58364c;
#ifdef __LP64__
extern "C" void lom_log(int, const char *, ...);
extern "C" char *getenv(const char *);
static int lom_id_n, lom_id_on = -1, lom_id[8];
#define LOM_ID(i) lom_id[i]++
#else
#define LOM_ID(i)
#define LOM_CNT(id)
#endif
#ifdef __LP64__
struct E2R4 {
    int l, t, r, b;
};
struct E2Dl {
    int n;
    int p04, p08, p0c;
    E2R4 *arr;
};
extern E2Dl *g_583734;
#define E2DLN (g_583734->n)
#define E2DLAT(o) ((int *)((char *)g_583734->arr + (o)))
#else
extern int *g_583734;
#define E2DLN (*g_583734)
#define E2DLAT(o) ((int *)(g_583734[4] + (o)))
#endif
extern unsigned char g_583738;
extern int g_55c738;
extern int debug_step_blit_flags;
struct E2Pr {
    int *s;
    int a;
    int b;
    unsigned w;
    unsigned h;
    E2Pr() {}
    ~E2Pr() { E2G4C -= 0x14; }
};
struct E2Cv {
#ifdef __LP64__
    lom_iptr a0;
    int w;
    int lom_sp0;
    int h;
    int lom_sp1;
    int pitch;
    int lom_sp2;
    lom_iptr x10;
    int flags;
    int lom_sp3;
    lom_iptr f18, f1c;
#else
    int a[8];
#endif
    int f2() { return E2H(this); }
    void surface_clear_fields() __asm__("__ZN4G6Pl20surface_clear_fieldsEv");
    void surface_free() __asm__("__ZN4G6Pl12surface_freeEv");
    void f496560(E2Pr *r, int x, int y, int z) __asm__("__ZN5D4Pl418pl_blit_dim_496560EP4D4Spiih");
    void f496c10(E2Pr *r, int x, int y, int z, int b) __asm__("__ZN5D4Pl519pl_blit_dim2_496c10EP4D4Spiihh");
    void f496340(E2Pr *r, int x, int y, int z) __asm__("__ZN5D4Pl218surface_blit_keyedEP4D4Spiih");
    void f496880(E2Pr *r, int x, int y, int z, int b) __asm__("__ZN5D4Pl625surface_blit_keyed_shadowEP4D4Spiihh");
    void f496f70(E2Pr *r, int x, int y, int z) __asm__("__ZN5D4Pl318pl_blit_dim_496f70EP4D4Spiih");
    void f495640(E2Pr *r, int x, int y, short c, int z, int v, int o) __asm__("__ZN4D4Ds18map_outline_495640EP4D4Mpiisiii");
    int f47efd0(int r, int g, int b) __asm__("__ZN5D1Pal26font_surface_nearest_colorEiii");
    void f4946d0(int x0, int y0, int x1, int y1, short c) __asm__("__ZN4D4Ln17surface_draw_lineEiiiii");
    void surface_set_sub_rect(int *p, int *r) __asm__("__ZN4G6Pl20surface_set_sub_rectEPS_Pi");
};
struct E2Sf : E2Cv {
    E2Sf() { E2G48 += 0x20; surface_clear_fields(); }
#ifdef __LP64__
    E2Sf(int *p, int *q, lom_iptr r) __asm__("__ZN4G6PlC1EP5G6DdsP4G6O2P4G6O3");
#else
    E2Sf(int *p, int *q, int r);
#endif
    ~E2Sf() { E2G48 -= 0x20; surface_free(); }
};
extern ResMgr g_584ae8;
struct E2Ip {
    int f49e700(unsigned a, unsigned b) __asm__("__ZN4G7R123render_blit_rect_49e700Eii");
    int *imp_player_get_surface() __asm__("__ZN4G6Sw22imp_player_get_surfaceEv");
    void f49cc80(int *o) __asm__("__ZN4G6Sw7f49cc80EPi");
    unsigned imp_draw_49cd80(unsigned x, unsigned y, int a, int b, int c);
};
unsigned E2Ip::imp_draw_49cd80(unsigned px, unsigned py, int p3, int p4, int p5)
{
    char *t = (char *)this;
    LOM_CNT(7);
    unsigned char fb = PF(this, unsigned char, 88) & 0xfe;
    PF(this, unsigned char, 88) = fb;
#ifdef __LP64__
    if (lom_id_on < 0) lom_id_on = getenv("LOM_TRACE_LOC") != 0;
    if (lom_id_on && ++lom_id_n % 100 == 1) lom_log(1, "trace_id n=%d px=%u py=%u gate=%d fr=%d src=%d srch=%d pc=%d pix0=%d c0=%d", lom_id_n, px, py, lom_id[0], lom_id[1], lom_id[2], lom_id[3], lom_id[4], lom_id[5], lom_id[6]);
    if (PF(this, G6Fr *, 56) == 0) lom_id[1]++;
    if (((int *)PF(this, G6Ho *, 120)) == 0) lom_id[2]++;
    else if (((void *)PF(this, G6Ho *, 120)->h) == 0) lom_id[3]++;
#endif
    if (f49e700(px, py) == 0 && PF(this, G6Fr *, 56) != 0 && ((int *)PF(this, G6Ho *, 120)) != 0 && ((void *)PF(this, G6Ho *, 120)->h) != 0) {
        int *pc = imp_player_get_surface();
        if (pc == 0) { LOM_ID(4); LOM_CNT(9); }
        if (pc != 0) {
            int pl[2];
            f49cc80(pl);
            int y = pl[1] + py;
            unsigned x = px + pl[0];
            #ifdef __LP64__
            E2Sf s(pc, ((int *)PF(this, G6Ho *, 120)), (lom_iptr)PF(this, G6Fr *, 56));
#else
            E2Sf s(pc, E2SRC, E2FR);
#endif
            if (E2PIX(s) == 0) {
                LOM_ID(5);
                LOM_CNT(10);
                return 0;
            }
            {
                if (lom_cld(8, &(PF(this, int, 96))) != 0)
                    (s).x10 = (lom_cld(8, &PF(this, int, 96)));
                E2Pr r;
                r.h = PF(this, G6Fr *, 56)->h;
                r.w = PF(this, G6Fr *, 56)->w;
                r.b = 0;
                E2G4C += 0x14;
                r.a = 0;
                r.s = E2ADDR(s);
                E2Cv *c = (E2Cv *)g_584ae8.display_lock_back_buffer();
                if (c == 0) LOM_ID(6);
                if (c != 0) {
                    LOM_ID(7);
                    struct Fr { int cl[4]; int off, cnt, idx, l64, l60, l5c, l58; } f;
                    int ox, oy;
                    unsigned ow, oh;
                    int v;
                    if (p4 != 0)
                        E2H(c) = 0x180;
                    v = lom_sn_a120(PF(this, void *, 120));
                    if (r.w <= 0 || r.h <= 0)
                        LOM_CNT(11);
                    if (g_583734 == 0) {
                        LOM_CNT(12);
                        switch (p5) {
                        case 1:
                            if (v < 0)
                                c->f496560(&r, x, y, 0);
                            else
                                c->f496c10(&r, x, y, 0, v);
                            break;
                        case 2:
                            if (v < 0)
                                c->f496340(&r, x, y, 0);
                            else
                                c->f496880(&r, x, y, 0, v);
                            break;
                        case 3:
                            c->f496f70(&r, x, y, 0);
                            break;
                        }
                        if (p3 < 0) {
                            ow = r.w - 1;
                            oh = r.h - 1;
                            oy = y;
                            ox = x;
                        } else {
                            c->f495640(&r, x, y, (short)p3, 0, v, 1);
                            oy = y - 1;
                            ox = x - 1;
                            ow = r.w;
                            oh = r.h;
                        }
                        int bot = oh + y;
                        if (E2H(c) <= bot)
                            bot = E2H(c);
                        if (g_55c738 != 0)
                            g_584ae8.clip_500650(ox, oy, x + ow, bot);
                        if ((debug_step_blit_flags & 2) != 0)
                            g_584ae8.rect_menu_4779b0(ox, oy, x + ow, bot, 0xaaaa);
                    } else {
                        LOM_CNT(23);
                        f.cnt = E2DLN;
                        E2Sf pieces;
                        unsigned d = (-1 < p3);
                        f.idx = 0;
                        if (0 < f.cnt) {
                            f.l60 = x - d;
                            f.l58 = y - d;
                            f.l64 = d + x;
                            f.l5c = d + y;
                            f.off = 0;
                            do {
                                int *rc;
                                if (f.off < 0 || E2DLN <= f.idx)
                                    rc = 0;
                                else
                                    rc = E2DLAT(f.off);
                                f.cl[0] = rc[0];
                                if (rc[0] < f.l60)
                                    f.cl[0] = f.l60;
                                f.cl[1] = (LOM_UNSHIFTED("src/eng/49cd80_imp_draw_49cd80.cpp:244: []: object of unknown layout"), rc[1]);
                                if ((LOM_UNSHIFTED("src/eng/49cd80_imp_draw_49cd80.cpp:245: []: object of unknown layout"), rc[1]) < f.l58)
                                    f.cl[1] = f.l58;
                                int e = (r.w - 1) + f.l64;
                                f.cl[2] = (LOM_UNSHIFTED("src/eng/49cd80_imp_draw_49cd80.cpp:248: []: object of unknown layout"), rc[2]);
                                if (e <= (LOM_UNSHIFTED("src/eng/49cd80_imp_draw_49cd80.cpp:249: []: object of unknown layout"), rc[2]))
                                    f.cl[2] = e;
                                e = (r.h - 1) + f.l5c;
                                f.cl[3] = (LOM_UNSHIFTED("src/eng/49cd80_imp_draw_49cd80.cpp:252: []: object of unknown layout"), rc[3]);
                                if (e <= (LOM_UNSHIFTED("src/eng/49cd80_imp_draw_49cd80.cpp:253: []: object of unknown layout"), rc[3]))
                                    f.cl[3] = e;
                                if (f.cl[0] <= f.cl[2] && f.cl[1] <= f.cl[3]) {
                                    pieces.surface_set_sub_rect((int *)c, f.cl);
                                    unsigned ux = x - f.cl[0];
                                    int uy = y - f.cl[1];
                                    switch (p5) {
                                    case 1:
                                        if (v < 0)
                                            pieces.f496560(&r, ux, uy, 0);
                                        else
                                            pieces.f496c10(&r, ux, uy, 0, v);
                                        break;
                                    case 2:
                                        if (v < 0)
                                            pieces.f496340(&r, ux, uy, 0);
                                        else
                                            pieces.f496880(&r, ux, uy, 0, v);
                                        break;
                                    case 3:
                                        pieces.f496f70(&r, ux, uy, 0);
                                        break;
                                    }
                                    if (-1 < p3)
                                        pieces.f495640(&r, ux, uy, (short)p3, 0, v, 1);
                                    if ((debug_step_blit_flags & 0x10) != 0)
                                        g_584ae8.rect_menu_4779b0(f.cl[0], f.cl[1], f.cl[2], f.cl[3], 0xaaaa);
                                }
                                f.idx++;
                                f.off += 0x10;
                            } while (f.idx < f.cnt);
                        }
                    }
                    if ((g_583738 & 1) != 0) {
                        int col = c->f47efd0(0xff, 0xff, 0xff);
                        c->f4946d0(px - 5, py, px + 5, py, (short)col);
                        c->f4946d0(px, py - 5, px, py + 5, (short)col);
                        if (g_55c738 != 0)
                            g_584ae8.clip_500650(px - 5, py - 5, px + 5, py + 5);
                    }
                    g_584ae8.f4755a0_2((int *)c);
                }
                return 1;
            }
        }
    }
    LOM_CNT(8);
    return 0;
}
