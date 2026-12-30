#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
void G7Map::map_wrapped_midpoint(int p1, int p2, int p3, int p4, int *px, int *py)
{
    if (p1 > p3) {
        int t = p1;
        p1 = p3;
        p3 = t;
    }
    if (p2 > p4) {
        int t = p2;
        p2 = p4;
        p4 = t;
    }
    int hx = p3;
    int wx, wy;
    if (wrap == 0) {
        wx = 0;
        wy = 0;
    } else {
        wx = lw - (hx - p1) < hx - p1;
        wy = lh - (p4 - p2) < p4 - p2;
    }
    if (wx) {
        int m = (hx + p1 + lw) >> 1;
        *px = m;
        if (lw <= m)
            *px = m - lw;
    } else
        *px = (hx + p1) >> 1;
    if (wy) {
        int m = (p4 + p2 + lh) >> 1;
        *py = m;
        if (lh <= m) {
            *py = m - lh;
            return;
        }
    } else
        *py = (p4 + p2) >> 1;
}
