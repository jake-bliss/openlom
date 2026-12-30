#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
#include "../../include/lom/lp64.h"
int G9Ob::f4c8670()
{
    int best = -1;
    int m = 0;
    int i = 0;
    int *p = a5;
    do {
        int v = *p;
        if (v > m) {
            m = v;
            best = i;
        } else if (v == m) {
            best = -1;
        }
        i++;
        p++;
    } while (i < 16);
    if (best >= 0)
        return best;
    m = 0;
    i = 0;
    p = a1;
    do {
        int v = *p;
        if (v > m) {
            m = v;
            best = i;
        } else if (v == m) {
            best = -1;
        }
        i++;
        p++;
    } while (i < 16);
    if (best >= 0)
        return best;
    if (i10 >= 0)
        return i10;
    m = 0;
    i = 0;
    p = a0;
    do {
        int v = *p;
        if (v > m) {
            m = v;
            best = i;
        }
        if (v == m)
            best = -1;
        i++;
        p++;
    } while (i < 16);
    if (best >= 0)
        return best;
    int k = 0;
    int o = 0;
    char *pp = g_state.players[0].b;
    do {
        char *P;
        if (o < 0 || o >= 0x1d840)
            P = 0;
        else
            P = pp;
        if (P != 0 && map_region_has_race(*(int *)(P + (5876))))
            return k;
        o += 0x1d84;
        k++;
        pp += LOM_PLSTRIDE;
    } while (o < 0x1d840);
    return -1;
}
