#include "../../include/lom/unit.h"
#include "../../include/lom/types/c_G11En.h"
extern G11En *g_5d2cd8;
struct G11Hd {
    char p[0x84];
    char lom_gap_0[12]; G11En *list;
    G11En *treaty_find_promise(int a, int b);
};
G11En *G11Hd::treaty_find_promise(int a, int b)
{
    G11En *x = list;
    if (x == 0) {
        g_5d2cd8 = 0;
        return 0;
    }
    do {
        if (x->a == a && x->b == b) {
            g_5d2cd8 = x;
            return x;
        }
        x = x->next;
    } while (x != 0);
    g_5d2cd8 = x;
    return x;
}
