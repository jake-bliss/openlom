#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
#include "../../include/lom/lp64.h"
int G9Tm::region_map_flood_water_label(int pos, short tag)
{
    int n = 1;
    int off = pos * 6;
    *(short *)(a0 + 4 + off) = tag;
    a0[1 + off] = (a0[1 + off] & 1) | 2;
    int *q = LOM_I2P(int *, f1b4);
    int cur = pos;
    do {
        int next = -1;
        int d = 0;
        do {
            int s = f4c6190(cur, d);
            if (s != 0) {
                s += cur;
                if (next != -1) {
                    if ((a0[1 + s * 6] & 6) == 0) {
                        *q = s;
                        unsigned char *pb = (unsigned char *)(a0 + 1 + s * 6);
                        q++;
                        *pb = *pb | 4;
                    }
                } else {
                    unsigned char fl = a0[1 + s * 6];
                    if ((fl & 4) != 0 || (fl & 2) == 0)
                        next = s;
                }
            }
            d++;
        } while (d < 8);
        cur = next;
        if (next == -1) {
            int *r = LOM_I2P(int *, f1b4);
            int *w = r;
            for (; r < q; r++) {
                if ((a0[1 + *r * 6] & 4) != 0) {
                    *w = *r;
                    w++;
                }
            }
            if (w == LOM_I2P(int *, f1b4))
                return n;
            cur = *LOM_I2P(int *, f1b4);
            q = w;
        }
        off = cur * 6;
        a0[1 + off] = (a0[1 + off] & 1) | 2;
        *(short *)(a0 + 4 + off) = tag;
        n++;
    } while (1);
}
