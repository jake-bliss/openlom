#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
#include "../../include/lom/lp64.h"
#ifdef __LP64__
#define PI lom_iptr
extern "C" int lom_ft_native(const void *table, int idx, int *offset);
#else
#define PI int
#endif
int G12Sl::unit_get_attr_total(PI k, int *o)
{
#ifdef __LP64__
    k = (int)k;
#endif
    PI s;
    G12Eff *e;
    G12Un *u;
    int d;
    int tot;
    int n;
    G12Eff **lp;
    int kk;
#ifdef __LP64__
    s = (int)f00;
#else
    s = f00;
#endif
    if (s < 0 || s >= g_5cd2ec.cnt || g_5cd2ec.arr == 0)
        s = 0;
    else
        s = (PI)g_5cd2ec.arr + ( ( lom_ix ( s * 1000) - 0 ) / 1000 * 1104 + 0 ) ;
    if (s == 0) {
        g_584ae8.f5047d0(g_5742a4);
        return 0;
    }
    kk = k;
    if (k < 0x96) {
        if (k < 0 || g_5d3350[k].type != 0)
            return 0;
#ifdef __LP64__
        int off = g_5d3350[k].off;
        lom_ft_native(g_5d3350, (int)k, &off);
        k = *(int *)(off + s);
#else
        k = *(int *)(g_5d3350[k].off + s);
#endif
    } else {
#ifdef __LP64__
        int k2 = (int)k;
        if (unit_get_special_attr(k, &k2) == 0)
            return 0;
        k = k2;
#else
        if (unit_get_special_attr(k, &k) == 0)
            return 0;
#endif
    }
    s = 0;
    for (e = eff; e != 0; e = e->next) {
        if (e->f00 == kk)
            s += e->f04;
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
                        tot += e->f04;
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
