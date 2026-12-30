#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct Rst4a6200 {
    void f519b30(int) __asm__("__ZN4E4Lt35map_view_project_and_light_verticesEi");
};
extern Rst4a6200 g_5876d0;
struct M4a6200 : Map {
#define f44 (*(float *)((char *)this + 120))
    float f4a5210(int x, int y) __asm__("__ZN1S1fEii$eabe2646");
    void f4a59d0(int x, int y, float v) __asm__("__ZN7M4a59d017map_set_elevationEiif");
    int map_paint_elevation(int idx, float a, float b);
};
extern double g_54dac8;
extern double const_zero_double;
int M4a6200::map_paint_elevation(int idx, float a, float b)
{
    if (idx < 0)
        return 0;
    f44 = a;
    int col = idx % cw;
    float hi = 1.0f;
    float lo = -1.0f;
    int row = idx / cw;
    int dx = 0;
    do {
        int n = 2;
        int y = row;
        do {
            a = f4a5210(dx + col, y) + b;
            if (a < g_54dac8)
                a = 0.0f;
            f4a59d0(dx + col, y, a);
            if (!(hi < a))
                hi = a;
            if (lo < a)
                lo = a;
            y++;
            n--;
        } while (n != 0);
        dx++;
    } while (dx < 2);
    if (const_zero_double <= b || g_54dac8 <= lo) {
        if (const_zero_double < b && g_54dac8 <= lo) {
            tiledefs.lookup(cells[idx].tile);
            int rlo = row - 1;
            int rhi = row + 1;
            if (rlo <= rhi) {
                int &rc = *(int *)&b;
                rc = rhi - rlo + 1;
                do {
                    int clo = col - 1;
                    int chi = col + 1;
                    if (clo <= chi) {
                        int cc = chi - clo + 1;
                        do {
                            map_fit_terrain_to_elevation(col, row);
                            cc--;
                        } while (cc != 0);
                    }
                    rc--;
                } while (rc != 0);
            }
        }
    } else {
        dx = 0;
        do {
            int n = 2;
            int y = row;
            do {
                f4a5210(dx + col, y);
                f4a59d0(dx + col, y, 0.0f);
                y++;
                n--;
            } while (n != 0);
            dx++;
        } while (dx < 2);
        map_fit_terrain_to_elevation(col, row);
    }
    g_5876d0.f519b30(0);
    clear_entities();
    return 1;
}
