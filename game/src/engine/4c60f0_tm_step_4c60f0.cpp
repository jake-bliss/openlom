#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap16146.h"

#include "../../include/lom/game/map/terrain.h"
int G9Tm::f4c60f0(int pos, int dir)
{
    int w = a4;
    int rem = pos % w;
    int dxx = g_55d978[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5626232 + lom_ix(dir) * 4) - 5629164) / 4)];
    int dyy = g_55d998[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5626264 + lom_ix(dir) * 4) - 5629196) / 4)];
    int x = rem + dxx;
    int y = pos / w + dyy;
    if (x >= 0 && x < w && y >= 0 && y < a8) {
        int off = dyy * w + dxx;
        return (a0[1 + (pos + off) * 6] & 1) ? 0 : off;
    }
    return 0;
}
