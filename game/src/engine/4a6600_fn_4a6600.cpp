#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
extern float const_neg_half;
extern float float_half_map;
extern double const_neg_half_double;
struct XfR {
    void f469ae0(float *v) __asm__("__ZN8G3DLight16light_offset_posEPf");
};
extern XfR g_5876d0;
struct MapV : Map {
    void fn_4a6600(float *out, int x, int y);
};
void MapV::fn_4a6600(float *out, int x, int y)
{
    float h[4];
    h[0] = f4a5210_call(x, y);
    h[1] = f4a5210_call(x + 1, y);
    h[2] = f4a5210_call(x, y + 1);
    h[3] = f4a5210_call(x + 1, y + 1);
    out[0] = ((float)x - const_neg_half) - (float)(cw / 2);
    out[1] = ((float)y - const_neg_half) - (float)(ch / 2);
    out[2] = (float)((float)(h[3] * float_half_map - h[2] * const_neg_half_double) * float_half_map - (float)(h[1] * float_half_map - h[0] * const_neg_half_double) * const_neg_half_double);
    g_5876d0.f469ae0(out);
}
