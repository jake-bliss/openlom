#include "../../include/lom/unit.h"
#include "../../include/lom/types/c_g4cclip.h"
extern char g_5aa5fc[], g_5aa634[];
extern "C" __declspec(dllimport) int __stdcall ShowCursor(int);
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount(void);
#include "../../include/lom/direct.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/types/c_g6sw.h"
#include "../../include/lom/types/c_g9dlgcall.h"
#include "../../include/lom/types/c_g4cuicall.h"
#ifdef __LP64__
extern void *lom_583730;
#define g_583730 lom_583730
extern int g_58364c, g_55c738;
extern lom_iptr g_583734;
#else
extern int g_58364c, g_583730, g_583734, g_55c738;
#endif
extern int g_5aa12c[];
extern char g_584ae8[];
struct E1Gq {
    int *a;
    int b, c, d, e;
    E1Gq(int *a_, int b_, int c_, int d_, int e_) { g_58364c += 0x14; a = a_; b = b_; c = c_; d = d_; e = e_; }
    ~E1Gq() { g_58364c -= 0x14; }
};
struct E1Cl : G4CClip {};
struct E1Bx { void f471340(Rect4 r) __asm__("__ZN11J1Obj4713407f471340E6J1Rect"); Rect4 *widget_get_rect(Rect4 *out) __asm__("__lom_abi_4151f57876"); };
struct E1Ob { int f46bfc0() __asm__("__ZN7G3SObjB17script_str_46bfc0Ev"); int f46c1f0() __asm__("__ZN6G3SObj17script_val_46c1f0Ev"); void f46c3f0(int *s, int x, int y) __asm__("__ZN6G3TObj17ui_text_item_drawEPiii"); };
struct E1Im : G6Sw {
    int w[4];
    void f49cd80(int, int, int, int, int) __asm__("__ZN4E2Ip15imp_draw_49cd80Ejjiii");
char lom_gap_0[16]; };
struct E1Sf {
    void f497270(int a, int b, int c, int d, int e) __asm__("__ZN4D1Fr9fill_rectEiijit");
    void f495db0(int *p, int x, int y) __asm__("__ZN5E2Pl37pl_blitEP4E2Spii");
    void f496880(int *p, int x, int y, int z, int k) __asm__("__ZN5D4Pl625surface_blit_keyed_shadowEP4D4Spiihh");
    void f496340(int *p, int x, int y, int z) __asm__("__ZN5D4Pl218surface_blit_keyedEP4D4Spiih");
};
struct E1Rg { E1Sf *display_lock_back_buffer() __asm__("__ZN6G4CGfx24display_lock_back_bufferEv"); void display_unlock_back_buffer(E1Sf *s) __asm__("__ZN6G4CGfx26display_unlock_back_bufferEPi"); };
struct __attribute__((aligned(8))) E1Ui : G4CUiCall {
    int w[234];
    void ui_frame();
};
void E1Ui::ui_frame()
{
    int local_5c = 0, local_60 = 0;
    Rect4 b1;
    int bShow;
    int bVar3;
    if ((*(unsigned char *)(w + (137)) & 1) != 0) {
        if (w[(132)] < 0) return;
        w[(132)] = ShowCursor(0);
        return;
    }
    if (((G9DlgCall *)(g_584ae8 + (848)))->f4c9810() == 0 && (*(unsigned char *)(w + (137)) & 2) == 0) {
        bVar3 = 0;
        if (lom_cld(8, &(w[(134)])) == 0) goto L1;
        if (w[(132)] < 0) goto L2;
        bShow = 0;
    } else {
        bVar3 = 1;
    L1:
        if (0 <= w[(132)]) goto L2;
        bShow = 1;
    }
    w[(132)] = ShowCursor(bShow);
L2:
    if (lom_cld(8, &(w[(134)])) == 0 || bVar3) {
        w[(102)] = 0;
    } else {
        E1Im *im = (E1Im *)lom_cld(8, &(w[(134)]));
        im->f49cb20(&local_5c, &local_60, 1, -1);
        Rect4 *r = im->sw_rect(&b1, w[(84)] - local_5c, w[(85)] - local_60);
        ((E1Cl *)(w + (4)))->dirty_region_add_rect(*r);
#ifdef __LP64__
        lom_cst ( 8 , & ( ((int *)im)[( 6 )] ) , ( (int)(GetTickCount() % 399 / 100)) ) ;
#else
        im->w[3] = (int)(GetTickCount() % 399 / 100);
#endif
        ((E1Im *)lom_cld(8, &(w[(134)])))->imp_player_step_frame();
        im = (E1Im *)lom_cld(8, &(w[(134)]));
        im->f49cb20(&local_5c, &local_60, 1, -1);
        r = im->sw_rect(&b1, w[(84)] - local_5c, w[(85)] - local_60);
        b1 = *r;
        ((E1Bx *)(w + (86)))->f471340(*r);
    }
    if (lom_cld(8, &(w[0])) == 0 || bVar3) {
        w[(124)] = 0;
    } else {
        int l = w[(130)] + w[(84)];
        int t = w[(131)] + w[(85)];
        int r = ((E1Ob *)lom_cld(8, &(w[0])))->f46bfc0() + l;
        int b = ((E1Ob *)lom_cld(8, &(w[0])))->f46c1f0() + t;
        Rect4 q = { l, t, r, b };
        ((E1Bx *)(w + (108)))->f471340(q);
    }
    if (cursor_drag_box_active() == 0 || bVar3) {
        int *p = w + (162);
        for (int n = 4; n != 0; n--) {
            *p = 0;
            p += (22);
        }
    } else {
        Rect4 q1 = { w[(142)], w[(143)], w[(142)], w[(145)] };
        ((E1Bx *)(w + (146)))->f471340(q1);
        Rect4 q2 = { w[(144)], w[(143)], w[(144)], w[(145)] };
        ((E1Bx *)(w + (168)))->f471340(q2);
        Rect4 q3 = { w[(142)] + 1, w[(143)], w[(144)] - 1, w[(143)] };
        ((E1Bx *)(w + (190)))->f471340(q3);
        Rect4 q4 = { w[(142)] + 1, w[(145)], w[(144)] - 1, w[(145)] };
        ((E1Bx *)(w + (212)))->f471340(q4);
    }
    if (w[(16)] != 2 || bVar3) {
        w[(60)] = 0;
    } else {
        Rect4 q = { w[(66)], w[(67)], w[(30)] + w[(66)], w[(32)] + w[(67)] };
        ((E1Bx *)(w + (44)))->f471340(q);
    }
    if (g_5aa12c[(586)] == 0 || bVar3) {
        g_5aa12c[(520)] = 0;
    } else {
        Rect4 q = { 0, 0x16c, g_5aa12c[(490)], g_5aa12c[(492)] + 0x16c };
        ((E1Bx *)(g_5aa12c + (504)))->f471340(q);
    }
    g_5aa12c[(528)] = 0;
#ifdef __LP64__
    int *q = g_5aa12c + (160);
    for (int k = 4; k != 0; k--) {
        if (q[0] == 0) {
            q[(34)] = 0;
            q[(74)] = 0;
        } else {
            Rect4 r1 = { q[(40)], q[(41)], q[(4)] + q[(40)], q[(6)] + q[(41)] };
            ((E1Bx *)&q[(18)])->f471340(r1);
            g_5aa12c[(528)] = 1;
            Rect4 r2 = { q[(80)], q[(81)], q[(44)] + q[(80)], q[(46)] + q[(81)] };
            ((E1Bx *)(q + (58)))->f471340(r2);
        }
        q += (82);
    }
#else
    int *pp = g_5aa12c + 0x7a;
    do {
        if (pp[-0x12] == 0) {
            *pp = 0;
            pp[0x18] = 0;
        } else {
            Rect4 q = { pp[6], pp[7], pp[-0xf] + pp[6], pp[-0xe] + pp[7] };
            ((E1Bx *)&pp[-8])->f471340(q);
            g_5aa12c[0x147] = 1;
            Rect4 q2 = { pp[0x1e], pp[0x1f], pp[9] + pp[0x1e], pp[10] + pp[0x1f] };
            ((E1Bx *)(pp + 0x10))->f471340(q2);
        }
        pp += 0x32;
    } while (LOM_P2I(pp) < LOM_P2I(g_5aa634));
#endif
    if (!bVar3 && (lom_cld(8, &(w[0])) != 0 || cursor_drag_box_active() != 0 || w[(16)] == 2 || g_5aa12c[(586)] != 0 || g_5aa12c[(528)] != 0)) {
        E1Sf *s = ((E1Rg *)g_584ae8)->display_lock_back_buffer();
        if (s != 0) {
            if (lom_cld(8, &(w[0])) != 0) ((E1Ob *)lom_cld(8, &(w[0])))->f46c3f0((int *)s, w[(130)] + w[(84)], w[(131)] + w[(85)]);
            if (cursor_drag_box_active() != 0) {
                int x0 = w[(142)], x1 = w[(144)];
                int hh = w[(145)] - w[(143)] + 1;
                s->f497270(x0, w[(143)], 1, hh, w[(138)]);
                s->f497270(w[(144)], w[(143)], 1, hh, w[(138)]);
                unsigned ww = x1 - x0 - 1;
                s->f497270(w[(142)] + 1, w[(143)], ww, 1, w[(138)]);
                s->f497270(w[(142)] + 1, w[(145)], ww, 1, w[(138)]);
                int *e = w + (146);
                for (int n = 4; n != 0; n--) {
                    ((E1Cl *)(w + (4)))->dirty_region_add_rect(*((E1Bx *)e)->widget_get_rect(&b1));
                    e += (22);
                }
            }
            if (w[(16)] == 2) {
                E1Gq g(w + (28), 0, 0, w[(30)], w[(32)]);
                ((E1Cl *)(w + (4)))->dirty_region_add_rect(*((E1Bx *)(w + (44)))->widget_get_rect(&b1));
                if (w[(76)] == 0) s->f495db0((int *)&g, w[(66)], w[(67)]);
                else s->f496880((int *)&g, w[(66)], w[(67)], 0, 0x32);
            }
            if (g_5aa12c[(586)] != 0) {
                E1Gq g(g_5aa12c + (488), 0, 0, g_5aa12c[(490)], g_5aa12c[(492)]);
                ((E1Cl *)(w + (4)))->dirty_region_add_rect(*((E1Bx *)(g_5aa12c + (504)))->widget_get_rect(&b1));
                s->f496880((int *)&g, 0, 0x16c, 0, 1);
            }
#ifdef __LP64__
            int *q2 = g_5aa12c + (160);
            for (int m = 4; m != 0; m--) {
                if (q2[0] != 0) {
                    E1Gq g1(q2 + 2, 0, 0, q2[(4)], q2[(6)]);
                    ((E1Cl *)(w + (4)))->dirty_region_add_rect(*((E1Bx *)(q2 + (18)))->widget_get_rect(&b1));
                    s->f496340((int *)&g1, q2[(40)], q2[(41)], 0);
                    Rect4 t2;
                    E1Gq g2(q2 + (42), 0, 0, q2[(44)], q2[(46)]);
                    ((E1Cl *)(w + (4)))->dirty_region_add_rect(*((E1Bx *)(q2 + (58)))->widget_get_rect(&t2));
                    s->f496340((int *)&g2, q2[(80)], q2[(81)], 0);
                }
                q2 += (82);
            }
#else
            int *pq = g_5aa12c + 0x6c;
            do {
                if (pq[-4] != 0) {
                    E1Gq g1(pq - 2, 0, 0, pq[-1], pq[0]);
                    ((E1Cl *)(w + 3))->dirty_region_add_rect(*((E1Bx *)(pq + 6))->widget_get_rect(&b1));
                    s->f496340((int *)&g1, pq[0x14], pq[0x15], 0);
                    Rect4 t2;
                    E1Gq g2(pq + 0x16, 0, 0, pq[0x17], pq[0x18]);
                    ((E1Cl *)(w + 3))->dirty_region_add_rect(*((E1Bx *)(pq + 0x1e))->widget_get_rect(&t2));
                    s->f496340((int *)&g2, pq[0x2c], pq[0x2d], 0);
                }
                pq += 0x32;
            } while (LOM_P2I(pq) < LOM_P2I(g_5aa5fc));
#endif
            ((E1Rg *)g_584ae8)->display_unlock_back_buffer(s);
        }
    }
    #ifdef __LP64__
    void *u5 = g_583730;
    lom_iptr u6 = g_583734;
    int u4 = g_55c738;
#else
    int u6 = g_583734, u5 = g_583730, u4 = g_55c738;
#endif
    if (lom_cld(8, &(w[(134)])) != 0 && !bVar3) {
        g_583730 = 0;
        g_55c738 = 0;
        g_583734 = 0;
        ((E1Im *)lom_cld(8, &(w[(134)])))->f49cd80(w[(84)] - local_5c, w[(85)] - local_60, -1, 0, 2);
        Rect4 *r = ((E1Im *)lom_cld(8, &(w[(134)])))->sw_rect(&b1, w[(84)] - local_5c, w[(85)] - local_60);
        ((E1Cl *)(w + (4)))->dirty_region_add_rect(*r);
    }
    g_55c738 = u4;
    g_583730 = u5;
    g_583734 = u6;
}
