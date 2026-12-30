#include "../../include/lom/unit.h"
extern "C" double __cdecl cos(double);
extern "C" double __cdecl sin(double);
#pragma intrinsic(cos, sin)
#include "../../include/lom/game/core/engine.h"
struct Rst4a59d0 {
    void f517a50(int, int) __asm__("__ZN4S51722map_view_update_vertexEii");
};
extern Rst4a59d0 g_5876d0;
struct M4a59d0 : Map {
    int map_set_elevation(int x, int y, float v);
};
extern double double_half_height_limit;
extern float two_pi_f;
extern double quarter_d;
extern double const_zero_double;
extern float g_54daa8;
extern float g_54daac;
extern float const_neg_half;
int M4a59d0::map_set_elevation(int x, int y, float v)
{
    int idx = cell_index(x, y);
    int up = 0;
    if (!(cells[idx].elev < v))
        up = 1;
    cells[idx].elev = v;
    g_5876d0.f517a50(x, y);
    map_fit_terrain_to_elevation(x, y);
    map_fit_terrain_to_elevation(x - 1, y);
    map_fit_terrain_to_elevation(x, y - 1);
    map_fit_terrain_to_elevation(x - 1, y - 1);
    float lc = 1.0f;
    float lim;
    {
        int m = ch;
        if (cw >= ch)
            m = lom_cld(8, &(cw));
        lim = (float)((double)m * double_half_height_limit);
    }
    while (lc < lim) {
        float step;
        {
            int den = cw + ch;
            step = (float)((two_pi_f / (float)den) * quarter_d);
        }
        float tv;
        if (up)
            tv = f0c() * (lc - double_half_height_limit) + v;
        else {
            tv = v - (lc - double_half_height_limit) * f0c();
            if (tv < const_zero_double)
                return 1;
        }
        int hit = 0;
        float ang = 0.0f;
        do {
            int cx = (int)(cos(ang) * lc) + x;
            int cy = (int)(sin(ang) * lc) + y;
            int ci = cell_index(cx, cy);
            float *pf = &cells[ci].elev;
            if (up) {
                if (!(tv - g_54daa8 < *pf))
                    goto skip;
            } else if (tv - g_54daac <= *pf)
                goto skip;
            *pf = tv;
            g_5876d0.f517a50(cx, cy);
            map_fit_terrain_to_elevation(cx, cy);
            map_fit_terrain_to_elevation(cx - 1, cy);
            map_fit_terrain_to_elevation(cx, cy - 1);
            map_fit_terrain_to_elevation(cx - 1, cy - 1);
            hit = 1;
        skip:
            ang = step + ang;
        } while (ang < two_pi_f);
        if (!hit)
            return 1;
        lc = lc - const_neg_half;
    }
    return 1;
}
