#include "../../include/lom/unit.h"
struct G11En {
    char p[0x14];
    char lom_gap_0[20]; G11En *next;
};
extern G11En *g_5d2cd8;
extern G11En *g_5d2cbc;
struct G11Hd {
    char p[0x84];
    char lom_gap_0[12]; G11En *list;
    void treaty_release_promises();
};
void G11Hd::treaty_release_promises()
{
    if (g_5d2cd8 != 0) {
        for (G11En *x = list; x != 0; x = x->next) {
            if (x == g_5d2cd8) {
                g_5d2cd8 = 0;
                break;
            }
        }
    }
    G11En *h = list;
    if (h != 0) {
        G11En *last = h;
        G11En *x = h->next;
        if (x != 0) {
            do {
                last = x;
                x = x->next;
            } while (x != 0);
        }
        last->next = g_5d2cbc;
        g_5d2cbc = h;
    }
    list = 0;
}
