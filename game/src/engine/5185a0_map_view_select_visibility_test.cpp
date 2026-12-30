#include "../../include/lom/unit.h"
struct G11Rc {
    int a, b, c, d;
};
struct G11Gr {
    char pad[0x218];
    char lom_gap_0[4]; int mode;
    int kind;
#ifdef __LP64__
    int (*fn)(void *, int, int, G11Rc);
#else
    int (G11Gr::*fn)(int, int, G11Rc);
#endif
    void map_view_select_visibility_test();
    int f5187b0(int, int, G11Rc) __asm__("__ZN5G11Gr13boxoff_5187b0Eii5G11Rc");
    int f5188a0(int, int, G11Rc) __asm__("__ZN5G11Gr13boxoff_5188a0Eii5G11Rc");
    int f518970(int, int, G11Rc) __asm__("__ZN5G11Gr13boxoff_518970Eii5G11Rc");
    int f518a50(int, int, G11Rc) __asm__("__ZN5G11Gr13boxoff_518a50Eii5G11Rc");
    int f518630(int, int, G11Rc) __asm__("__ZN5G11Gr10box_518630Eii5G11Rc");
    int f518690(int, int, G11Rc) __asm__("__ZN5G11Gr10box_518690Eii5G11Rc");
    int f5186f0(int, int, G11Rc) __asm__("__ZN5G11Gr10box_5186f0Eii5G11Rc");
    int f518750(int, int, G11Rc) __asm__("__ZN5G11Gr10box_518750Eii5G11Rc");
};
#ifdef __LP64__
static int view_f5188a0(void *o, int x, int y, G11Rc r)
{
    return ((G11Gr *)o)->f5188a0(x, y, r);
}
static int view_f518970(void *o, int x, int y, G11Rc r)
{
    return ((G11Gr *)o)->f518970(x, y, r);
}
static int view_f518a50(void *o, int x, int y, G11Rc r)
{
    return ((G11Gr *)o)->f518a50(x, y, r);
}
static int view_f5187b0(void *o, int x, int y, G11Rc r)
{
    return ((G11Gr *)o)->f5187b0(x, y, r);
}
static int view_f518690(void *o, int x, int y, G11Rc r)
{
    return ((G11Gr *)o)->f518690(x, y, r);
}
static int view_f5186f0(void *o, int x, int y, G11Rc r)
{
    return ((G11Gr *)o)->f5186f0(x, y, r);
}
static int view_f518750(void *o, int x, int y, G11Rc r)
{
    return ((G11Gr *)o)->f518750(x, y, r);
}
static int view_f518630(void *o, int x, int y, G11Rc r)
{
    return ((G11Gr *)o)->f518630(x, y, r);
}
#define VIEW_PICK(f) fn = &view_##f
#else
#define VIEW_PICK(f) fn = &G11Gr::f
#endif
void G11Gr::map_view_select_visibility_test()
{
    if (mode) {
        switch (kind) {
        case 2:
            VIEW_PICK(f5188a0);
            break;
        case 4:
            VIEW_PICK(f518970);
            break;
        case 6:
            VIEW_PICK(f518a50);
            break;
        default:
            VIEW_PICK(f5187b0);
            break;
        }
    } else {
        switch (kind) {
        case 2:
            VIEW_PICK(f518690);
            break;
        case 4:
            VIEW_PICK(f5186f0);
            break;
        case 6:
            VIEW_PICK(f518750);
            break;
        default:
            VIEW_PICK(f518630);
            break;
        }
    }
}
