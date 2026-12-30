#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
#include "../../include/lom/lp64.h"
void G9Lt::f4ea160(unsigned a, int b, int c, int d)
{
    unsigned lo = a;
    if (c <= (int)a)
        lo = c;
    int ox = n218;
    if (c <= (int)a)
        c = a;
    int xr = c - ox;
    int by = b;
    if (d <= b)
        by = d;
    int oy = n21c;
    if (b < d)
        b = d;
    G6Pl4 *p = imp_table.graphic_get_doodad(a4);
    unsigned w;
    unsigned h;
    if (p == 0) {
        p = imp_table.graphic_get_doodad(a8);
        w = a;
        if (p != 0)
            w = p->d;
    } else {
        w = p->d;
    }
    int k = n20c;
    a = 0;
    if (-1 < k - 1) {
        G9Rc *c2 = &r[k - 1];
        h = w;
        do {
            a = a << 1;
            if (p == 0) {
                G6Pl4 *q = imp_table.graphic_get_doodad(c2->x8);
                if (q == 0) {
                    w = 0;
                    h = 0;
                } else {
                    w = q->d;
                    h = w;
                }
            }
            if (c2->x0 <= xr && c2->x4 <= b - oy && (int)(lo - ox) <= (int)(c2->x0 + w) && by - oy <= (int)(c2->x4 + h))
                a = a | 1;
            c2--;
            k--;
        } while (k != 0);
    }
    unsigned old = n228;
    if ((unsigned)a != old) {
        n228 = a;
        unsigned dif = a ^ old;
        int i = 0;
        if (0 < n20c) {
            G9Rc *e = &r[0];
            unsigned m = dif;
            do {
                if ((m & 1) != 0)
                    e->xc = (unsigned)(e->xc == 0);
                e++;
                m = m >> 1;
                i++;
            } while (i < n20c);
        }
        if (dif != 0) {
            n22c = 1;
            game_script_vm->f4d05e0(n210, LOM_SVSTORED(n214));
        }
    }
}
