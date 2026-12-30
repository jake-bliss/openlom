#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
extern "C" int abs(int);
#pragma intrinsic(abs)
int G9Tm::region_map_mark_border_line(int p1, int p2, int p3, int p4)
{
    if (p1 < 0 || a4 <= p1 || p2 < 0 || p2 >= a8 || p3 < 0 || a4 <= p3 || p4 < 0 || a8 <= p4)
        return 0;
    int dx = p3 - p1;
    int dy = p4 - p2;
    int ax = abs(dx);
    int ay = abs(dy);
    if (ax > ay) {
        ax++;
        if (dx < 0)
            dx = -1;
        else if (dx > 0)
            dx = 1;
        if (ax > 1)
            dy = (dy << 16) / (ax - 1);
        int fy = p2 * 0x10000 + 0x8000;
        if (ax != 0) {
            do {
                int yy = fy >> 16;
                fy += dy;
                unsigned char *pb = (unsigned char *)a0 + 1 + (yy * a4 + p1) * 6;
                *pb |= 1;
                ax--;
                p1 += dx;
            } while (ax != 0);
            return 1;
        }
    } else {
        ay++;
        if (dy < 0)
            dy = -1;
        else if (dy > 0)
            dy = 1;
        if (ay > 1)
            dx = (dx << 16) / (ay - 1);
        int fx = p1 * 0x10000 + 0x8000;
        for (; ay != 0; ay--) {
            int row = p2 * a4;
            int xx = fx >> 16;
            fx += dx;
            p2 += dy;
            unsigned char *pb = (unsigned char *)a0 + 1 + (row + xx) * 6;
            *pb |= 1;
        }
    }
    return 1;
}
