#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
extern double d_54daa0;
extern float f_54dac0, f_54da90;
struct Self : Map {
    float map_height_at(float a, float b);
};
float Self::map_height_at(float a, float b)
{
    char *self = (char *)this;
    a = (float)(PF(self, int, 168) >> 1) + a;
    b = (float)(PF(self, int, 176) >> 1) + b;
    int ix = (int)a;
    int iy = (int)b;
    float fx = a - (float)ix;
    if (fx < d_54daa0)
        fx = fx - f_54dac0;
    float fy = b - (float)iy;
    if (fy < d_54daa0)
        fy = fy - f_54dac0;
    float p = f4a5210_call(ix, iy);
    float q = f4a5210_call(ix + 1, iy);
    float r = f4a5210_call(ix, iy + 1);
    float s = f4a5210_call(ix + 1, iy + 1);
    return (f_54da90 - fy) * (q * fx + p * (f_54da90 - fx)) + (s * fx + r * (f_54da90 - fx)) * fy;
}
