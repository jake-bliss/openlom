#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
#include "../../include/lom/lp64.h"
#ifdef __LP64__
extern "C" int lom_ft_native(const void *table, int idx, int *offset);
#endif
struct D2Sx : G12Sl {
    int sl_attr_fixed(int k, int *o);
};
int D2Sx::sl_attr_fixed(int kk, int *o)
{
    lom_iptr s;
    G12Eff *e;
    G12Un *u;
    int d;
    int tot;
    int n;
    G12Eff **lp;
    int k;
#ifdef __LP64__
    s = (int)f00;
#else
    s = f00;
#endif
    if (s < 0 || s >= g_5cd2ec.cnt || g_5cd2ec.arr == 0)
        s = 0;
    else
        s = (lom_iptr)g_5cd2ec.arr + ((lom_ix(s * 1000) - 0) / 1000 * 1104 + 0);
    if (s == 0) {
        g_584ae8.f5047d0(g_5742a4);
        return 0;
    }
    k = kk;
    if (kk < 0x96) {
        if (kk < 0)
            return 0;
#ifdef __LP64__
        int off = g_5d3350[kk].off;
        lom_ft_native(g_5d3350, kk, &off);
        char *p = (char *)(off + s);
#else
        char *p = (char *)(g_5d3350[kk].off + s);
#endif
        if (g_5d3350[kk].type == 4) {
            k = *(int *)p;
        } else {
            if (g_5d3350[kk].type != 3)
                return 0;
            k = (int)(*(float *)p * 256.0);
        }
    } else {
        if (f5271e0(kk, &k) == 0)
            return 0;
    }
    s = 0;
    for (e = eff; e != 0; e = e->next) {
        if (e->f00 == kk)
            s += e->f04 << 8;
    }
    u = unit_get_figure_group();
    if (u != 0) {
        d = u->count;
        tot = 0;
        if (0 < d) {
            lp = u->lists;
            n = d;
            do {
                for (e = *lp; e != 0; e = e->next) {
                    if (e->f00 == kk)
                        tot += e->f04 << 8;
                }
                lp++;
                n--;
            } while (n != 0);
        }
        if (d != 0)
            s += tot / d;
    }
    *o = s + k;
    return 1;
}
