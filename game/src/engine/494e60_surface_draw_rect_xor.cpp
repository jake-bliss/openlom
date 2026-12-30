#include "../../include/lom/unit.h"
#include "../../include/lom/types/surf_rec.h"
#include "../../include/lom/game/graphics/surfaces.h"
struct D4Surf : SurfRec {
    void surface_draw_rect_xor(int x0, int y0, int x1, int y1, unsigned pat);
};
void D4Surf::surface_draw_rect_xor(int x0, int y0, int x1, int y1, unsigned pat)
{
    if (f00 == 0)
        return;
    int w0 = x1 - x0 + 1;
    int h0 = y1 - y0 + 1;
    if (x0 < 0) {
        w0 += x0;
        x0 = 0;
    }
    if (y0 < 0) {
        h0 += y0;
        y0 = 0;
    }
    if (w0 + x0 >= f04)
        w0 = f04 - x0;
    if (h0 + y0 >= f08)
        h0 = f08 - y0;
    if ((f14 & 4) == 0) {
        int p = f0c;
        unsigned char *q = f00 + y0 * p + x0;
        int i;
        for (i = 0; i < w0; i++)
            if (pat & 0xffff & (1 << (i & 0xf)))
                q[i] = ~q[i];
        q += p;
        unsigned char *r = q + w0;
        for (i = 1; i < h0 - 1; i++) {
            if ((pat & 0xffff & (1 << (i & 0xf))) != 0) {
                *q = ~*q;
                if (1 < w0)
                    r[-1] = ~r[-1];
            }
            q += p;
            r += p;
        }
        for (i = 0; i < w0; i++)
            if (pat & 0xffff & (1 << (i & 0xf)))
                q[i] = ~q[i];
    } else {
        int p2 = (int)f0c >> 1;
        unsigned short *q = (unsigned short *)(f00 + (f0c & 0xfffffffe) * y0 + x0 * 2);
        int i = 0;
        if (0 < w0) {
            unsigned short *t = q;
            do {
                if ((pat & 0xffff & (1 << (i & 0xf))) != 0)
                    *t = ~*t;
                i++;
                t++;
            } while (i < w0);
        }
        i = 1;
        q += p2;
        if (1 < h0 - 1) {
            do {
                if ((pat & 0xffff & (1 << (i & 0xf))) != 0) {
                    *q = ~*q;
                    if (1 < w0)
                        q[w0 - 1] = ~q[w0 - 1];
                }
                i++;
                q += p2;
            } while (i < h0 - 1);
        }
        i = 0;
        if (0 < w0) {
            do {
                if ((pat & 0xffff & (1 << (i & 0xf))) != 0)
                    *q = ~*q;
                i++;
                q++;
            } while (i < w0);
        }
    }
}
