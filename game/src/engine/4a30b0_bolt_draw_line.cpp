#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
extern "C" int abs(int);
#pragma intrinsic(abs)
#ifdef __LP64__
extern char g_585238[];
struct G7ElSd {
    unsigned head[10];
    unsigned lo, hi;
};
#endif
void G7El::bolt_draw_line(int x0, int y0, int x1, int y1)
{
    int sy = 1;
    int sx = 1;
    unsigned short v = lightning_palette_colors[w34 * 0x100 + w28];
#ifdef __LP64__
    short *dst = (short *)(((unsigned long)((G7ElSd *)g_585238)->hi << 32) | ((G7ElSd *)g_585238)->lo);
#else
    short *dst = ui_locked_surface_pixels;
#endif
    int dx = abs(x1 - x0);
    int dy = abs(y1 - y0);
    int stride = g_585248 >> 1;
    if (x1 < x0)
        sx = -1;
    if (y1 < y0)
        sy = -1;
    if (dy < dx) {
        int e = dy * 2 - dx;
        int n = dx + 1;
        if (n > 0) {
            int row = stride * y0;
            do {
                int inc = dy;
                if (e >= 0) {
                    y0 += sy;
                    row += stride * sy;
                    inc = dy - dx;
                }
                e += inc * 2;
                x0 += sx;
                if (0 < x0 && x0 < 0x27f - w30 && 0 < y0 && y0 < 0x17f - w30) {
                    dst[x0 + row] = v;
                    int k = 1;
                    if (1 < w30) {
                        short *p = dst + 1 + x0 + row;
                        short *q = dst + stride + x0 + row;
                        do {
                            *p = v;
                            *q = v;
                            k++;
                            p++;
                            q += stride;
                        } while (k < w30);
                    }
                }
            } while (--n != 0);
        }
    } else {
        int e = dx * 2 - dy;
        int n = dy + 1;
        if (n > 0) {
            int row = stride * y0;
            do {
                int inc = dx;
                if (e >= 0) {
                    x0 += sx;
                    inc = dx - dy;
                }
                e += inc * 2;
                y0 += sy;
                row += stride * sy;
                if (0 < x0 && x0 < 0x27f - w30 && 0 < y0 && y0 < 0x17f - w30) {
                    int k = 1;
                    dst[x0 + row] = v;
                    if (1 < w30) {
                        short *p = dst + 1 + x0 + row;
                        short *q = dst + stride + x0 + row;
                        do {
                            *p = v;
                            *q = v;
                            k++;
                            p++;
                            q += stride;
                        } while (k < w30);
                    }
                }
            } while (--n != 0);
        }
    }
}
