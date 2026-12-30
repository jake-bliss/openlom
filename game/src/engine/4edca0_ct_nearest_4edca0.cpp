#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
#include "../../include/lom/lp64.h"
int G9Ct::f4edca0(int a, int b, int c)
{
    int best = 99999;
    int bi = -1;
    char *u;
    if (c < 0 || c >= g_5cd2f0 || g_5cd2f4 == 0)
        u = 0;
    else
        u = g_5cd2f4 + ((lom_ix(c * 1000) - 0) / 1000 * 1104 + 0);
    unsigned m = *(unsigned *)(u + (40)) & 0x1c0000;
    unsigned t = f4a4c50(a);
    int k = f4a8300(a, 0);
    lom_iptr e;
    if (k != -1)
        e = (lom_iptr)((G9Cx *)&g_5aa12c)->f482ac0(k, 0);
    else
        e = a;
    if ((m & t) != 0) {
        if (e == 0) {
            if (pl[a].a == 0)
                return a;
        } else {
            if (((G9Ez *)e)->army_is_prisoner() == 0 && ((G9Ez *)e)->f48 == b && ((G9Ez *)e)->f415e90(c) != 0)
                return a;
        }
    }
    int j = 0;
    if (0 < cnt) {
        do {
            if (pl[j].a == 0) {
                t = f4a4c50(j);
                if ((m & t) != 0) {
                    int d = f4a8a50(a, j);
                    if (d < best) {
                        best = d;
                        bi = j;
                    }
                }
            } else {
                t = f4a4c50(j);
                if ((m & t) != 0) {
                    int k2 = f4a8300(j, 0);
                    if (k2 != -1) {
                        G9Ez *e2 = (G9Ez *)((G9Cx *)&g_5aa12c)->f482ac0(k2, 0);
                        if (e2 != 0 && e2->army_is_prisoner() == 0 && e2->f48 == b && e2->f415e90(c) != 0) {
                            int d = f4a8a50(a, j);
                            if (d < best) {
                                best = d;
                                bi = j;
                            }
                        }
                    }
                }
            }
            j++;
        } while (j < cnt);
    }
    if (bi == -1)
        return a;
    return bi;
}
