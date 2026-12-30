#include "../../include/lom/unit.h"
#include "../../include/lom/types/c_G11En.h"
struct G11Pl {
    G11En *head;
    G11En *f50bfe0() __asm__("__ZN8G11PPool22node_pool_alloc_50bfe0Ev");
};
extern G11Pl g_5d2cbc;
extern G11En *g_5d2cd8;
struct G11Hd {
    char p[0x84];
    char lom_gap_0[12]; G11En *list;
    G11En *f50a570(int a, int b) __asm__("__ZN5G11Hd19treaty_find_promiseEii");
    int treaty_add_promise(int a, int b, int c, int d);
};
int G11Hd::treaty_add_promise(int a, int b, int c, int d)
{
    f50a570(a, b);
    if (g_5d2cd8 == 0) {
        g_5d2cd8 = g_5d2cbc.f50bfe0();
        if (g_5d2cd8 == 0)
            return 0;
        lom_cst(8, &(g_5d2cd8->b),  (b));
        lom_cst(8, &(g_5d2cd8->a),  (a));
        lom_cst(8, &(g_5d2cd8->c),  (c));
        lom_cst(8, &(g_5d2cd8->e),  (0));
    } else {
        lom_cst(8, &(g_5d2cd8->c),  (g_5d2cd8->c + c));
    }
    lom_cst(8, &(g_5d2cd8->d),  (d));
    return 1;
}
