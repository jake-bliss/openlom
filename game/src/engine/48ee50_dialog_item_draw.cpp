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
extern char imp_table[];
extern int g_58364c;
struct E2Ub {
    int *dialog_background_image() __asm__("__ZN4G5Ui23dialog_background_imageEv");
};
struct __attribute__((aligned(8))) E2Ms {
    char c[0x20];
    void surface_clear_fields() __asm__("__ZN4G6Pl20surface_clear_fieldsEv");
    void surface_free() __asm__("__ZN4G6Pl12surface_freeEv");
    E2Ms()
    {
        surface_memory_bytes += 0x20;
        surface_clear_fields();
    }
    ~E2Ms()
    {
        surface_memory_bytes -= 0x20;
        surface_free();
    }
#ifdef __LP64__
                    
#endif
char lom_gap_0[32]; };
struct __attribute__((aligned(8))) E2Rc5 {
    int a; char lom_gap_0[4]; int  b; int  c; int  d; int  e;
    E2Rc5(const E2Rc5 &o)
    {
        g_58364c += 0x14;
        *this = o;
    }
    ~E2Rc5() { g_58364c -= 0x14; }
};
struct E2Im {
    int graphic_width() __asm__("__ZN6G6ImpQ13graphic_widthEv");
    int graphic_height() __asm__("__ZN6G6ImpQ14graphic_heightEv");
    int graphic_bounds(G5Rect *r, int x, int y) __asm__("__ZN5G6Imp14graphic_boundsEP6G5Rectii");
    void graphic_draw(G5Surf *s, int x, int y, int a, int b) __asm__("__ZN5G6Imp12graphic_drawEP4G6Pliiii");
};
void G5Win::dialog_item_draw(int *p, int a)
{
    G5Rect r;
#ifdef __LP64__
    unsigned x = (((lom_win *)(LOM_UR_OWN(this)))->f3c) + *(int *)this;
    int y = (((lom_win *)(LOM_UR_OWN(this)))->f40) + *(int *)((char *)this + ( 8 ));
#else
    unsigned x = *(int *)(*(int *)((char *)this + 0x28) + 0x3c) + *(int *)this;
    int y = *(int *)(*(int *)((char *)this + 0x28) + 0x40) + *(int *)((char *)this + 4);
#endif
    E2Ms m;
    E2Im *o = (E2Im *)((G5ImpY *)&imp_table)->graphic_slot_at(WID0I);
    if (o == 0) {
        G5Win *w = (G5Win *)((G5ResY *)&g_res)->f5005f0(WID0U);
        if (w != 0)
            w->dialog_paint((G5Surf *)p);
    } else {
        if (o->graphic_bounds(&r, x, y) != 0) {
#ifdef __LP64__
            if (a != 0 && (*(unsigned char *)&(((lom_win *)(LOM_UR_OWN(this)))->f04) & 8) == 0) {
                int *q = ((E2Ub *)LOM_UR_OWN(this))->dialog_background_image();
#else
            if (a != 0 && (*(unsigned char *)(*(int *)((char *)this + 0x28) + 4) & 8) == 0) {
                int *q = ((E2Ub *)*(int *)((char *)this + 0x28))->dialog_background_image();
#endif
                if (q != 0) {
                    E2Rc5 c(*(E2Rc5 *)q);
                    c.b += *(int *)this;
                    c.c += *(int *)((char *)this + (8));
                    c.d = o->graphic_width();
                    c.e = o->graphic_height();
                    ((G5Surf *)p)->f495db0((int *)&c, x, y);
                }
            }
            o->graphic_draw((G5Surf *)p, x, y, -1, 1);
            ((G5Reg *)&g_res)->f500650(r);
        }
    }
}
