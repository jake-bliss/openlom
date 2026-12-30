#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
#include "../../include/lom/lp64.h"
#ifdef __LP64__
#define WID0I ((int)(((lom_win *)(this))->f0c[0].f0))
#define WID0U (((lom_win *)(this))->f0c[0].f0)
#else
#define WID0I (*(int *)((char *)this + 0xc))
#define WID0U (*(unsigned *)((char *)this + 0xc))
#endif
#ifdef __LP64__
#define E2OWN() LOM_UR_OWN(this)
#define E2T1() LOM_UR_TAG(this, 1)
#define E2V1() LOM_UR_VAL(this, 1)
#define E2P1() ((int *)LOM_UR_VAL(this, 1))
#define E2T2() LOM_UR_TAG(this, 2)
#define E2P2() ((int *)LOM_UR_VAL(this, 2))
#else
#define E2OWN() (*(int *)((char *)this + 0x28))
#define E2T1() (*(int *)((char *)this + 0x18))
#define E2V1() (*(int *)((char *)this + 0x1c))
#define E2P1() (*(int **)((char *)this + 0x1c))
#define E2T2() (*(unsigned *)((char *)this + 0x20))
#define E2P2() (*(int **)((char *)this + 0x24))
#endif
#include "../../include/lom/direct.h"
extern char imp_table[];
struct E2WnA { int f48dd30(int a, unsigned b, int c) __asm__("__ZN5D4Win15dialog_on_mouseEiji"); };
struct E2WnB { int ui_slider_bar_mouse(int a, unsigned b, int c) __asm__("__ZN4G9Lo19ui_slider_bar_mouseEiii"); };
struct E2WnC { int f46c700(int a, unsigned b, int c) __asm__("__ZN6G3NObj21container_mouse_eventEiii"); };
struct E2WnD { void ui_selection_box_mouse(int a, unsigned b, int c) __asm__("__ZN4G9Lt22ui_selection_box_mouseEiii"); };
struct E2WnO : G5ObjU { void f4983a0(lom_iptr a, int b, int c, lom_iptr d) __asm__("__ZN4G6Ic7f4983a0Eliil"); };
extern int g_55c33c, g_55c330;
struct E2Win : G5Win {
    int win_event(int a, unsigned b, int c);
};
#define E2P(r, lr) { \
    g5_reg[0] = 0; g5_reg[2] = 0; g5_reg[3] = 0; \
    ((G5Win *)this)->dialog_item_draw(r, 1); \
    ((G5Reg *)&g_res)->display_unlock_back_buffer(r); \
    G5Rect *rr = ((G5Win *)this)->dialog_item_bounds(&lr); \
    ((G5Reg *)&g_res)->f500650(*rr); \
    ((G5Reg *)&g_res)->f476c20(); }
#define E2CLR() { *(int *)&g_5d20a0 = 0; g_583618 = 0; g_58360c = g_55c330; g_55c33c = -1; }
extern "C" void lom_trail(const char *);
#define E2RUN(what, t, p) { lom_trail(what " proc start"); g5_unit->f4d09a0(t, p, 0); lom_trail(what " proc end"); }
int E2Win::win_event(int a, unsigned b, int c)
{
    G5Rect l20, l10;
    int *w = ((G5ResY *)&g_res)->f5005f0(WID0I);
    if (w != 0)
        return ((E2WnA *)w)->f48dd30(a, b, c);
    char *q = ((G5ImpY *)&imp_table)->graphic_get_slider(WID0I);
    if (q != 0) {
        int r = ((E2WnB *)q)->ui_slider_bar_mouse(a, b, c);
        if (r != 0) {
            int *p = ((G5Reg *)&g_res)->display_lock_back_buffer();
            if (p != 0)
                E2P(p, l20)
        }
        return r;
    }
    void *v = ((G5ImpY *)&imp_table)->graphic_get_container(WID0I);
    if (v != 0)
        return ((E2WnC *)v)->f46c700(a, b, c);
    char *u = ((G5ImpY *)&imp_table)->graphic_get_selection_box(WID0I);
    if (u != 0)
        ((E2WnD *)u)->ui_selection_box_mouse(a, b, c);
    switch (a) {
    case 0x201: {
        G5ImpO *o = ((G5ImpY *)&imp_table)->graphic_get_button(WID0I);
        if (o != 0) {
            o->button_set_pressed(1);
            int *p = ((G5Reg *)&g_res)->display_lock_back_buffer();
            if (p != 0)
                E2P(p, l20)
            else
                OutputDebugStringA(g5_s55c340);
            if ((o->fl & 0x10) != 0) {
                *(int *)&g_5d20a0 = 1;
                ((E2WnO *)&g_5d20a0)->f4983a0(E2OWN(), WID0I, E2T1(), E2V1());
                if (g5_unit != 0)
                    E2RUN("button held", E2T1(), E2P1())
                g_583618 = 0;
                g_58360c = g_55c330;
                g_55c33c = WID0I;
                return 1;
            }
        }
        break;
    }
    case 0x202: {
        G5ImpO *o = ((G5ImpY *)&imp_table)->graphic_get_button(WID0I);
        if (o != 0 && (o->fl & 8) == 0) {
            o->button_set_pressed(0);
            int *p = ((G5Reg *)&g_res)->display_lock_back_buffer();
            if (p != 0)
                E2P(p, l10)
        }
        if (o != 0 && (o->fl & 0x10) != 0) {
            *(int *)&g_5d20a0 = 0;
            g_583618 = 0;
            g_58360c = g_55c330;
            g_55c33c = -1;
            lom_trail("held button released");
            return 1;
        }
        if (g5_unit != 0) {
            if (o != 0)
                E2RUN("button click", E2T1(), E2P1())
            else
                E2RUN("window click", E2T1(), E2P1())
            return 1;
        }
        break;
    }
    case 0x204:
        if (g_55c33c == -1)
            return 1;
        goto clr;
    case 0x205:
        if (g_55c33c != -1)
            E2CLR()
        if (g5_unit != 0) {
            E2RUN("right click", E2T2(), E2P2())
            return 1;
        }
    case 0x200:
        if (g_55c33c == -1)
            return 1;
        if (g_55c33c == WID0I)
            return 1;
        if (*(int *)&g_5d20a0 == 0)
            return 1;
    clr:
        E2CLR()
        break;
    }
    return 1;
}
