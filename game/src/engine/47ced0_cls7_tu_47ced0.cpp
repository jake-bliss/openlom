#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap16146.h"

#include "../../include/lom/game/core/engine.h"
extern int g_5ae9c4, map_grid_width, g_5ae9b8;
extern int g_55b050[];
extern int g_55b070[];
extern float g_54d9b8;
extern float g_54d9bc;
extern double g_54d9c0;
extern Map g_5ae958;
struct Cu47c {
    int f455660(int) __asm__("__ZN9G3ASlots310slots3_getEi");
    void f455750(int, int *, int *) __asm__("__ZN4Cls715cls7_turn_deltaEiPiS0_");
};
extern Cu47c g_5ae8e8;
struct Xf47c { void f469ae0(float *v) __asm__("__ZN8G3DLight16light_offset_posEPf"); };
extern Xf47c g_5876d0;
struct __attribute__((aligned(8))) Ob47c {
    char p00[0x4c];
    char lom_gap_0[76]; int f4c;
    char p50[0x24];
    int f74;
    int f78;
    int f7c;
    float cls7_tu_47ced0(int k);
};
float Ob47c::cls7_tu_47ced0(int k)
{
    int rem = k % g_5ae9c4;
    int quo = k / g_5ae9c4;
    int o1, o2;
    if (f4c == g_5ae8e8.f455660(2))
        g_5ae8e8.f455750(2, &o1, &o2);
    else
        g_5ae8e8.f455750(1, &o1, &o2);
    int x = rem + o1;
    int y = quo + o2;
    float px, py;
    if (f78 < f7c) {
        int i = f74;
        float fx = (float)x - g_54d9b8;
        float fy = (float)y - g_54d9b8;
        float gx = (float)(g_55b050[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5615696 + lom_ix(i) * 4) - 5618140) / 4)] + x) - g_54d9b8;
        float gy = (float)(g_55b070[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5615728 + lom_ix(i) * 4) - 5618172) / 4)] + y) - g_54d9b8;
        px = gx + (fx - gx) * (float)f78 / (float)f7c;
        py = gy + (fy - gy) * (float)f78 / (float)f7c;
    } else {
        px = (float)x - g_54d9b8;
        py = (float)y - g_54d9b8;
    }
    int iy = (int)py;
    int ix = (int)px;
    float h[4];
    h[0] = g_5ae958.f4a5210_call(ix, iy);
    h[1] = g_5ae958.f4a5210_call(ix + 1, iy);
    h[2] = g_5ae958.f4a5210_call(ix, iy + 1);
    h[3] = g_5ae958.f4a5210_call(ix + 1, iy + 1);
    int cw = map_grid_width;
    int ch = g_5ae9b8;
    float pxw = px;
    if (px < g_54d9bc) pxw = px + (float)cw;
    float pyw = py;
    if (py < g_54d9bc) pyw = (float)ch + py;
    int ipx = (int)pxw;
    float fracx = pxw - (float)ipx;
    int ipy = (int)pyw;
    double ofx = 1.0 - fracx;
    float fracy = pyw - (float)ipy;
    float v[11];
    v[0] = px - (float)(cw / 2);
    v[1] = py - (float)(ch / 2);
    v[2] = (h[0] * ofx + fracx * h[1]) * (1.0 - fracy) + (h[2] * ofx + fracx * h[3]) * fracy;
    g_5876d0.f469ae0(v);
    return v[5];
}
