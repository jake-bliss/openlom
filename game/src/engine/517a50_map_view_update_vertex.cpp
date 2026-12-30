extern "C" void *memcpy(void *, const void *, decltype(sizeof 0));
#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/view_cam.h"
struct C517 {
    float f[11];
};
struct Cm517 {
    C517 *f4a5f40(C517 *out, int x, int y) __asm__("__ZN4Self9fn_4a5f40EPfii");
    int f4a5170(int x, int y) __asm__("__ZN3Map10cell_indexEii");
};
extern Cm517 g_5ae958;
extern char *map_cells;
#ifdef __LP64__
extern float g_lom_edge_worldx;
extern float g_lom_edge_clipx;
#endif
extern float light_dir_x, g_58772c, light_dir_z;
extern double g_54e9a0, g_54e998;
void ViewCam::map_view_update_vertex(int x, int y)
{
    C517 tmp;
    C517 c;
    int v;
#ifdef __LP64__
    g_lom_edge_worldx = 0.0f;
    g_lom_edge_clipx = 0.0f;
#endif
    if (x < 0)
        x = x % cw + cw;
    else if (x >= cw)
        x = x % cw;
    if (y < 0)
        y = y % ch + ch;
    else if (y >= ch)
        y = y % ch;
    c = *g_5ae958.f4a5f40(&tmp, x, y);
    f469b10(&c);
    if (c.f[7] * g_58772c + c.f[6] * light_dir_x + c.f[8] * light_dir_z >= g_54e9a0)
        v = f202a4 << 16;
    else
        v = (int)((double)(f202a4 << 16) - f202a8 * (c.f[7] * g_58772c + c.f[6] * light_dir_x + c.f[8] * light_dir_z) * g_54e998);
    if (v < 0)
        v = 0;
    if (v > 0xff0000)
        v = 0xff0000;
    int idx = g_5ae958.f4a5170(x, y);
    short *cell = (short *)(map_cells + idx * 8);
    v = (0x80 - cell[1]) * v >> 7;
    rows[y][x].x = (short)(int)c.f[3];
    rows[y][x].y = (short)(int)c.f[4];
    rows[y][x].u = v;
    if (f218 != 0) {
        if (x == 0) {
            c = *g_5ae958.f4a5f40(&tmp, cw, y);
            f469b10(&c);
            rows[y][cw].x = (short)(int)c.f[3];
            rows[y][cw].y = (short)(int)c.f[4];
            rows[y][cw].u = v;
        }
        if (y == 0) {
            c = *g_5ae958.f4a5f40(&tmp, x, ch);
            f469b10(&c);
            rows[ch][x].x = (short)(int)c.f[3];
            rows[ch][x].y = (short)(int)c.f[4];
            rows[ch][x].u = v;
        }
        if (x == 0 && y == 0) {
            c = *g_5ae958.f4a5f40(&tmp, cw, ch);
            f469b10(&c);
            rows[ch][cw].x = (short)(int)c.f[3];
            rows[ch][cw].y = (short)(int)c.f[4];
            rows[ch][cw].u = v;
        }
    }
    int yy = y - 1;
    int n = 2;
    do {
        int ry = yy;
        if (yy < 0) {
            if (f218 == 0)
                goto nexty;
            ry = yy + ch;
        }
        {
            int xx = x - 1;
            int m = 2;
            do {
                int rx = xx;
                if (xx < 0) {
                    if (f218 == 0)
                        goto nextx;
                    rx = xx + cw;
                }
                f512350(rx, ry);
            nextx:
                xx++;
                m--;
            } while (m != 0);
        }
    nexty:
        yy++;
        n--;
    } while (n != 0);
}
