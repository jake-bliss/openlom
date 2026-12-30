#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/surfaces.h"
struct D4Ln {
    unsigned char *buf;
    int w;
    char lom_gap_0[4]; int h;
    char lom_gap_1[4]; int stride;
    char lom_gap_2[4]; int f10;
    char lom_gap_3[4]; unsigned f14;
    void surface_draw_line(int x0, int y0, int x1, int y1, int color);
};
void D4Ln::surface_draw_line(int x0, int y0, int x1, int y1, int color)
{
    if (buf == 0) return;
    int dx = x1 - x0;
    int dy = y1 - y0;
    if (x0 < 0) {
        if (dx == 0) return;
        y0 -= dy * x0 / dx;
        dx = x1;
        x0 = 0;
        dy = y1 - y0;
    } else if (x0 >= w) {
        if (dx == 0) return;
        y0 -= (x0 - w + 1) * dy / dx;
        x0 = w - 1;
        dx = x1 - x0;
        dy = y1 - y0;
    }
    if (y0 < 0) {
        if (dy == 0) return;
        x0 -= dx * y0 / dy;
        if (x0 < 0 || x0 >= w) return;
        dx = x1 - x0;
        dy = y1;
        y0 = 0;
    } else if (y0 >= h) {
        if (dy == 0) return;
        x0 -= (y0 - h + 1) * dx / dy;
        if (x0 < 0 || x0 >= w) return;
        y0 = h - 1;
        dx = x1 - x0;
        dy = y1 - y0;
    }
    if (x1 < 0) {
        if (dx == 0) return;
        y1 -= dy * x1 / dx;
        x1 = 0;
        dx = -x0;
        dy = y1 - y0;
    } else if (x1 >= w) {
        if (dx == 0) return;
        y1 -= (x1 - w + 1) * dy / dx;
        x1 = w - 1;
        dx = x1 - x0;
        dy = y1 - y0;
    }
    if (y1 < 0) {
        if (dy == 0) return;
        x1 -= dx * y1 / dy;
        if (x1 < 0 || x1 >= w) return;
        y1 = 0;
        dx = x1 - x0;
        dy = -y0;
    } else if (y1 >= h) {
        if (dy == 0) return;
        x1 -= (y1 - h + 1) * dx / dy;
        if (x1 < 0 || x1 >= w) return;
        y1 = h - 1;
        dx = x1 - x0;
        dy = y1 - y0;
    }
    int adx = dx < 0 ? -dx : dx;
    int ady = dy < 0 ? -dy : dy;
    int n, slope;
    if (adx > ady) {
        if (dx > 0) {
            n = dx + 1;
            slope = (dy << 16) / dx;
            y0 <<= 16;
        } else {
            n = 1 - dx;
            x0 = x1;
            y0 = y1 << 16;
            slope = (dy << 16) / dx;
        }
        if (f14 & 4) {
            int st = stride >> 1;
            short *p = (short *)buf;
            while (n != 0) {
                p[(y0 >> 16) * st + x0] = (short)color;
                y0 += slope;
                x0++;
                n--;
            }
        } else {
            while (n != 0) {
                buf[(y0 >> 16) * stride + x0] = (unsigned char)color;
                x0++;
                y0 += slope;
                n--;
            }
        }
    } else {
        if (dy > 0) {
            n = dy + 1;
            slope = (dx << 16) / dy;
            x0 <<= 16;
        } else if (dy < 0) {
            n = 1 - dy;
            x0 = x1 << 16;
            y0 = y1;
            slope = (dx << 16) / dy;
        } else {
            n = 1;
            slope = 0;
        }
        if (f14 & 4) {
            int st = stride >> 1;
            short *p = (short *)buf;
            while (n != 0) {
                p[y0 * st + (x0 >> 16)] = (short)color;
                x0 += slope;
                y0++;
                n--;
            }
        } else {
            while (n != 0) {
                buf[y0 * stride + (x0 >> 16)] = (unsigned char)color;
                y0++;
                x0 += slope;
                n--;
            }
        }
    }
}
