#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap16146.h"

#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/direct.h"
#define TDOK(td, i) ((i) >= 0 && (i) < (td)->count && (td)->refs != 0)
int MapT::map_fit_terrain_to_elevation(int x, int y)
{
    int list[256];
    int nb[8];
    int cnt[8];
    int idx, lo, hi, n, i, j, k;
    float mx, mn, v;
    TdB9 *td;
    int tid, best, bestc;
    if (cells == 0)
        return 0;
    idx = cell_index(x, y);
    v = f4a5210(x, y);
    mx = v;
    mn = v;
    v = f4a5210(x + 1, y);
    if (v < mn) mn = v;
    if (!(v < mx)) mx = v;
    v = f4a5210(x, y + 1);
    if (v < mn) mn = v;
    if (!(v < mx)) mx = v;
    v = f4a5210(x + 1, y + 1);
    if (v < mn) mn = v;
    if (!(v < mx)) mx = v;
    lo = (int)(mn * g_54da84);
    hi = (int)(mx * g_54da84);
    n = 0;
    td = (TdB9 *)&tiledefs;
    tid = td->lookup(cells[idx].tile);
    if (hi <= 0) {
        for (i = 0; i < PF(this, int, 360); i++) {
            if (TDOK(td, i)) {
                if (td->loaded == 0)
                    td->init();
                if (td->refs[i] >= 1 && (td->attr(i, 0) & 1))
                    list[n++] = i;
            }
        }
    } else {
        int cur = PF(this, int, 120);
        if (TDOK(td, cur)) {
            if (td->loaded == 0)
                td->init();
            if (td->refs[cur] >= 1) {
                int a1 = td->attr(cur, 1);
                int a2 = td->attr(cur, 2);
                if (a1 <= hi && a2 >= lo)
                    return f4a5cb0(x, y, cur);
            }
        }
        {
            int a1 = td->attr(tid, 1);
            int a2 = td->attr(tid, 2);
            int a0 = td->attr(tid, 0) & 1;
            if (a1 <= hi && a2 >= lo && a0 == 0)
                return 0;
        }
        for (i = 0; i < PF(this, int, 360); i++) {
            if (TDOK(td, i)) {
                if (td->loaded == 0)
                    td->init();
                if (td->refs[i] >= 1) {
                    int a1 = td->attr(i, 1);
                    int a2 = td->attr(i, 2);
                    int a0 = td->attr(i, 0) & 1;
                    if (a1 <= hi && a2 >= lo && a0 == 0)
                        list[n++] = i;
                }
            }
        }
        if (n == 0) {
            OutputDebugStringA(g_55cb54);
            return 0;
        }
    }
    for (j = 0; j < 8; j++)
        nb[j] = td->lookup(get_tile(g_55c9a0[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5622176 + lom_ix(j) * 4) - 5625028) / 4)] + x, g_55c9c0[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5622208 + lom_ix(j) * 4) - 5625060) / 4)] + y));
    for (j = 0; j < 8; j++) {
        cnt[j] = 0;
        for (k = 0; k < 8; k++)
            if (nb[j] == nb[k])
                cnt[j]++;
    }
    best = -1;
    bestc = 0;
    for (i = 0; i < n; i++) {
        for (j = 0; j < 8; j++)
            if (nb[j] == list[i])
                break;
        if (j < 8 && bestc < cnt[j]) {
            best = nb[j];
            bestc = cnt[j];
        }
    }
    if (bestc != 0)
        return f4a5cb0(x, y, best);
    if (n > 0)
        return f4a5cb0(x, y, list[h53a110() % n]);
    return 0;
}
