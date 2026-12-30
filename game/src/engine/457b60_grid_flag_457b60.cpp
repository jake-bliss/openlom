#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct E1Tg {
    void f4551f0(int a, int b, int c) __asm__("__ZN5G2rSl26city_battle_set_wall_bytesEccc");
    void f455890(int a, int b, int c, int d, int e) __asm__("__ZN9G3AArmy5s9army_set5Eiicii");
};
struct E1Gr : Map {
    void grid_flag(int p1, int p2, int p3, int p4, int p5, int p6, int p7, int p8, int p9);
};
extern int g_5ae918;
extern E1Tg g_5ae8e8;
static int e1abs(int v)
{
    return v < 0 ? -v : v;
}
void E1Gr::grid_flag(int p1, int p2, int p3, int p4, int p5, int p6, int p7, int p8, int p9)
{
    int cnt = 0;
    float sum = 0.0f;
    for (int ya = p2; ya <= p4; ya++) {
        if (p1 <= p3) {
            cnt += 1 + (p3 - p1);
            int xa = p1;
            do {
                int i = cell_index(xa, ya);
                xa++;
                sum += cells[i].elev;
            } while (xa <= p3);
        }
    }
    if (cnt > 0)
        sum = sum / (float)cnt;
    for (int y = 0; y < lh; y++) {
        for (int x = 0; x < lw; x++) {
            int i = cell_index(x, y);
            cells[i].elev = sum;
            int k = y * lw + x;
            locs[k].flags &= 0xff5c0fff;
            unsigned *q;
            if (x < p1 || x > p3 || y < p2 || y > p4) {
                if (p9 == 1) {
                    if (x < p3)
                        goto hi;
                    if (y > p2)
                        goto lo;
                    if (e1abs(y - p2) >= e1abs(x - p3))
                        goto hi;
                    goto lo;
                }
                if (p9 == 3) {
                    if (x < p3)
                        goto hi;
                    if (y < p4)
                        goto lo;
                    if (e1abs(y - p4) >= e1abs(x - p3))
                        goto hi;
                    goto lo;
                }
                if (p9 == 5) {
                    if (y < p4)
                        goto lo;
                    if (x > p1)
                        goto hi;
                    if (e1abs(y - p4) >= e1abs(x - p1))
                        goto hi;
                    goto lo;
                }
                if (p9 == 7) {
                    if (x > p1)
                        goto hi;
                    if (y > p2)
                        goto lo;
                    if (e1abs(y - p2) >= e1abs(x - p1))
                        goto hi;
                    goto lo;
                }
            } else {
                locs[k].flags |= 0x1000;
            }
            continue;
        hi:
            locs[k].flags |= 0x4000;
            continue;
        lo:
            locs[k].flags |= 0x2000;
        }
    }
    int cx;
    if (p1 < 1 || lw - 1 <= p1)
        cx = p3 + 1;
    else
        cx = p1 - 1;
    int cy;
    if (p2 < 1 || lh - 1 <= p2)
        cy = p4 + 1;
    else
        cy = p2 - 1;
    for (; p2 <= p4; p2++) {
        int i = cell_index(cx, p2);
        cells[i].elev = map_neighbour_avg(cx, p2);
    }
    for (; p1 <= p3; p1++) {
        int i = cell_index(p1, cy);
        cells[i].elev = map_neighbour_avg(p1, cy);
    }
    if (g_5ae918 > 1) {
        if (p7 == 0 || p7 == 4) {
            for (int j = 0; j < 3; j++) {
                int k = (p6 * lw + j - 1) + p5;
                locs[k].flags &= 0xff5c0fff;
                ((unsigned char *)&locs[k].flags)[2] |= 1;
                locs[k].flags |= 0x400000;
            }
        } else {
            for (int j = 0; j < 3; j++) {
                int k = (j - 1 + p6) * lw + p5;
                locs[k].flags &= 0xff5c0fff;
                ((unsigned char *)&locs[k].flags)[1] |= 0x80;
                locs[k].flags |= 0x400000;
            }
        }
    }
    g_5ae8e8.f4551f0(p7, p8, p9);
    g_5ae8e8.f455890(p5, p6, p7, -1, -1);
}
