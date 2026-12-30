#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
#include "../../include/lom/lp64.h"
extern int g_5d3858, g_574404, g_574408, g_57440c, g_574410;
struct D2Z9c {
    lom_iptr f00;
    int *f04;
    int f08;
    char lom_gap_0[4]; int f0c;
    void f531b20(int n) __asm__("__ZN4D2Z98z9_allocEi");
    void f531c70(int n) __asm__("__ZN4D5Dj26map_compute_distance_fieldEi");
    int f531ed0(int n) __asm__("__ZN5D2Z108z10_pickEi");
    int z9_path(char *src, int to, int from, int *out, unsigned char *cost, int *outn, int maxn, int extra);
};
int D2Z9c::z9_path(char *src, int to, int from, int *out, unsigned char *cost, int *outn, int maxn, int extra)
{
    int w = g_5ae9c4;
    int n = map_height * w;
    int i;
    int *buf;
    int *p;
    int cnt;
    int cur;
    f0c = w;
    if (f08 != n) {
        f531b20(n);
        g_5d3858 = 0;
        g_574404 = -1;
        g_574408 = -1;
        g_57440c = -1;
    }
    for (i = 0; i < n; i++)
        f04[i] = cost[i];
    g_574404 = to;
    g_574408 = from;
    g_5d3858 = lom_cld(8, &(*(int *)(src + (168))));
    g_57440c = lom_cld(8, &(*(int *)(src + (384))));
    g_574410 = extra;
    f531c70(to);
    buf = (int *)eng_dbg_alloc(maxn * 4 + 4, eng_dbg_file, 0x3fa, 0);
    buf[0] = from;
    p = buf + 1;
    cnt = 1;
    cur = from;
    do {
        cur = f531ed0(cur);
        *p = cur;
        cnt++;
        p++;
        if (cur == to)
            goto found;
        if (cur == -1 || cnt >= maxn)
            break;
    } while (1);
    if (buf != 0)
        eng_dbg_free(buf, eng_dbg_file, 0x3eb, 0);
    g_5d3858 = 0;
    g_574404 = -1;
    g_574408 = -1;
    g_57440c = -1;
    return 0;
found:
    *outn = cnt - 1;
    for (i = cnt; i > 0; i--)
        out[cnt - i] = buf[i - 1];
    if (buf != 0)
        eng_dbg_free(buf, eng_dbg_file, 0x3eb, 0);
    g_574404 = -1;
    g_574408 = -1;
    g_57440c = -1;
    g_5d3858 = 0;
    return 1;
}
