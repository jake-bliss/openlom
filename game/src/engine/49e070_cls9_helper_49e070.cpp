#include "../../include/lom/unit.h"
extern int surface_memory_bytes;
extern int g_58364c;
extern int g_55c738;
extern unsigned char debug_step_blit_flags;
struct R4 {
    int l, t, r, b;
    R4() {}
    R4(int a, int b_, int c, int d) { l = a; t = b_; r = c; b = d; }
};
struct DirtyList {
    int n;
    int p04, p08, p0c;
    R4 *arr;
    R4 *at(int i) { return (i < 0 || i >= n) ? 0 : &arr[i]; }
};
extern DirtyList *g_583734;
struct __attribute__((aligned(8))) Bmp {
#if 0
    long data;
    int f04;
    int h;
    int f0c;
    int f10;
    int f14;
    char lom_p1c[4];
    long f18, f1c;
#else
    int data;
    char lom_gap_0[4]; int f04;
    char lom_gap_1[4]; int h;
    char lom_gap_2[4]; int f0c;
    char lom_gap_3[4]; int f10;
    char lom_gap_4[4]; int f14; char lom_gap_5[4]; int  f18; char lom_gap_6[4]; int  f1c;
#endif
    Bmp(void *src, void *pal, void *frame) __asm__("__ZN4G6PlC1EP5G6DdsP4G6O2P4G6O3");
    Bmp() { surface_memory_bytes += 0x20; surface_clear_fields(); }
    ~Bmp() { surface_memory_bytes -= 0x20; surface_free(); }
    void surface_clear_fields() __asm__("__ZN4G6Pl20surface_clear_fieldsEv");
    void surface_free() __asm__("__ZN4G6Pl12surface_freeEv");
    void surface_set_sub_rect(Bmp *src, R4 *clip) __asm__("__ZN4G6Pl20surface_set_sub_rectEPS_Pi");
};
struct Rect5 {
    Bmp *bmp;
    int x, y, w, h;
    Rect5(Bmp *b, int ax, int ay, int aw, int ah) { g_58364c += 0x14; bmp = b; x = ax; y = ay; w = aw; h = ah; }
    ~Rect5() { g_58364c -= 0x14; }
};
struct Surf {
#ifdef __LP64__
    long data;
#else
    int data;
#endif
    int f04;
    char lom_gap_0[4]; int h;
    void f43abd0(Rect5 *src, int *dst, int x, int y, int mode, int arg) __asm__("__ZN4E1Pl10surf_blendEP4E1BpS1_iiii");
    void f495640(Rect5 *src, int x, int y, short shade, int z, int tab, int one) __asm__("__ZN4D4Ds18map_outline_495640EP4D4Mpiisiii");
};
struct Gfx {
    Surf *display_lock_back_buffer() __asm__("__ZN6G4CGfx24display_lock_back_bufferEv");
    void display_unlock_back_buffer(Surf *s) __asm__("__ZN6G4CGfx26display_unlock_back_bufferEPi");
#ifdef __LP64__
    void f500650(int a, int b, int c, int d) __asm__("__ZN5G10Cp11clip_500650Eiiii");
    void f4779b0(int a, int b, int c, int d, unsigned color) __asm__("__ZN6E1Menu16rect_menu_4779b0Eiiiij");
    void f500650(R4 r) { f500650(r.l, r.t, r.r, r.b); }
    void f4779b0(R4 r, int color) { f4779b0(r.l, r.t, r.r, r.b, color); }
#else
    void f500650(R4 r);
    void f4779b0(R4 r, int color);
#endif
};
extern Gfx g_584ae8;
struct Frame {
    unsigned short f0, w, h;
};
struct __attribute__((aligned(8))) Pal {
    int data;
    char lom_gap_0[4]; char p04[0x120 - 4];
    char lom_gap_1[20]; int tab;
};
struct Pos {
    int x, y;
};
struct Imp {
    char p00[0x1c];
    char lom_gap_0[28]; Frame *frame;
    char p20[0x2c - 0x20];
    char lom_gap_1[12]; unsigned visible : 1;
    char lom_gap_2[7]; int f30;
    char lom_gap_3[4]; char p34[0x3c - 0x34];
    char lom_gap_4[8]; Pal *pal;
    int f49e700(int dx, int dy) __asm__("__ZN4G7R123render_blit_rect_49e700Eii");
    void f49cc80(Pos *out) __asm__("__ZN4G6Sw7f49cc80EPi");
    int *imp_player_render_to_scratch();
    void *imp_player_get_surface() __asm__("__ZN4G6Sw22imp_player_get_surfaceEv");
    int cls9_helper_49e070(Imp *dst, int dx, int dy, int shade, int flag, int arg);
};

int Imp::cls9_helper_49e070(Imp *dst, int dx, int dy, int shade, int flag, int arg)
{
    visible = 0;
    if (f49e700(dx, dy) == 0 && frame != 0 && pal != 0 && lom_cld(8, &(pal->data)) != 0 && dst != 0) {
        Pos a, b;
        f49cc80(&a);
        dst->f49cc80(&b);
        int ox = b.x - a.x;
        int oy = b.y - a.y;
        int *di = dst->imp_player_render_to_scratch();
        if (di != 0) {
            void *src = imp_player_get_surface();
            if (src != 0) {
                int x = a.x + dx;
                int y = a.y + dy;
                Bmp bm(src, pal, frame);
                if (lom_cld(8, &(bm.data)) == 0)
                    return 0;
                if (lom_cld(8, &(f30)) != 0)
                    bm.f10 = lom_cld(8, &(f30));
                if (ox < 0) {
                    di[(2)] -= ox;
                    di[(4)] += ox;
                    if (di[(4)] < 0)
                        di[(4)] = 0;
                    ox = 0;
                }
                if (oy < 0) {
                    di[(3)] -= oy;
                    di[(5)] += oy;
                    if (di[(5)] < 0)
                        di[(5)] = 0;
                    oy = 0;
                }
                int w = frame->w - ox;
                if (w >= di[(4)])
                    w = di[(4)];
                if (w < 0)
                    w = 0;
                int h = frame->h - oy;
                if (h >= di[(5)])
                    h = di[(5)];
                if (h < 0)
                    h = 0;
                Rect5 r1(&bm, ox, oy, w, h);
                Surf *s = g_584ae8.display_lock_back_buffer();
                if (s != 0) {
                    if (flag != 0)
                        lom_cst(8, &(s->h),  (0x180));
                    if (g_583734 == 0) {
                        int l = x + ox;
                        int t = y + oy;
                        s->f43abd0(&r1, di, l, t, 0xf, arg);
                        int r, bt;
                        if (shade >= 0) {
                            Rect5 r2(&bm, 0, 0, frame->w, frame->h);
                            s->f495640(&r2, x, y, (short)shade, 0, pal->tab, 1);
                            l = x - 1;
                            t = y - 1;
                            r = frame->w + x;
                            bt = frame->h + y;
                        } else {
                            r = r1.w + x - 1 + ox;
                            bt = r1.h + y - 1 + oy;
                        }
                        if (bt >= s->h)
                            bt = lom_cld(8, &(s->h));
                        if (g_55c738 != 0) {
                                                        g_584ae8.f500650(R4(l, t, r, bt));
                        }
                        if (debug_step_blit_flags & 2) {
                                                        g_584ae8.f4779b0(R4(l, t, r, bt), 0xaaaa);
                        }
                    } else {
                        int n = g_583734->n;
                        Bmp clip;
                        int one = shade >= 0;
                        for (int i = 0; i < n; i++) {
                            R4 *e = g_583734->at(i);
                            R4 c = *e;
                            int rb;
                            if (shade >= 0) {
                                if (c.l < x - one)
                                    c.l = x - one;
                                if (c.t < y - one)
                                    c.t = y - one;
                                if (c.r >= r1.w + one - 1 + x)
                                    c.r = r1.w + one - 1 + x;
                                rb = r1.h + one - 1 + y;
                            } else {
                                if (c.l < x - one + ox)
                                    c.l = x - one + ox;
                                if (c.t < y - one + oy)
                                    c.t = y - one + oy;
                                if (c.r >= r1.w + one + x - 1 + ox)
                                    c.r = r1.w + one + x - 1 + ox;
                                rb = r1.h + one + y - 1 + oy;
                            }
                            if (c.b >= rb)
                                c.b = rb;
                            if (c.l <= c.r && c.t <= c.b) {
                                clip.surface_set_sub_rect((Bmp *)s, &c);
                                int cx = x - c.l;
                                int cy = y - c.t;
                                ((Surf *)&clip)->f43abd0(&r1, di, cx + ox, cy + oy, 0xf, arg);
                                if (shade >= 0) {
                                    Rect5 r3(&bm, 0, 0, frame->w, frame->h);
                                    ((Surf *)&clip)->f495640(&r3, cx, cy, (short)shade, 0, pal->tab, 1);
                                }
                                if (debug_step_blit_flags & 0x10)
                                    g_584ae8.f4779b0(c, 0xffff);
                            }
                        }
                    }
                    g_584ae8.display_unlock_back_buffer(s);
                }
                return 1;
            }
        }
    }
    return 0;
}
