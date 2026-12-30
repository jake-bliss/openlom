#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/c_g6sw.h"
extern "C" double __cdecl atan2(double, double);
#pragma intrinsic(atan2)
extern const float g_54db78;
extern const float const_half;
extern const double double_half_missile;
extern const float g_54db8c;
extern const double const_neg_degrees_per_radian;
extern Map g_5ae958;
extern float map_gate_height;
extern float map_walk_height;
extern float wall_height;
struct M9Proj {
    float x, y, z;
    float sx, sy;
    int depth;
    char pad[0x2c - 0x18];
};
struct M9Cam {
    void f469ae0(M9Proj *p) __asm__("__ZN8G3DLight16light_offset_posEPf");
};
extern M9Cam g_5876d0;
inline int Cls9::land(int ix, int iy, unsigned *fwp)
{
    if (g_5ae958.wrap == 0 && (ix < 0 || ix >= g_5ae958.lw || iy < 0 || iy >= g_5ae958.lh))
        return 1;
    int nl = g_5ae958.loc_index(ix, iy);
    if (nl != loc1c) {
        if (g_5ae958.map_adjacent(loc1c, nl) == 0) {
            float e = g_5ae958.cells[loc1c].elev;
            if ((mode & 4) == 0) {
                if (g_5ae958.map_check_line_of_sight(loc1c, 0, nl, 0, cz - e) == 0)
                    return 1;
            }
        }
        g_5ae958.move_obj(this, loc1c, nl);
    }
    float h = g_5ae958.cells[loc1c].elev;
    g_5ae958.get_flagword_2(fwp, loc1c);
    unsigned fw = *fwp;
    if (fw & 0x400000)
        h = h + map_gate_height;
    else if (fw & 0x38000)
        h = h + wall_height;
    else if (fw & 0x200000)
        h = h + map_walk_height;
    else if (fw & 0x800000)
        h = h - map_walk_height * g_54db8c;
    if (h < cz)
        return 0;
    return 1;
}
void Cls9::vslot7()
{
    volatile int room;
    if ((flags & 2) == 0)
        return;
    unsigned m = mode;
    if (m & 1) {
        f4adce0();
    } else if (m & 8) {
        float x = vx + px;
        float y = vy + py;
        px = x;
        py = y;
        cx = x;
        cy = y;
    } else if (m & 0x10) {
        f4adb70();
    } else {
        float f = (float)t;
        float tt = f * f;
        cx = ax * tt * const_half + vx * f + px;
        cy = ay * tt * const_half + vy * f + py;
    }
    if (mode & 4) {
        volatile float v;
        int n = steps;
        if (n <= 0 || (v = (h1 - h0) / n) < double_half_missile)
            v = 0.5f;
        float lim = radius + radius;
        float d = g_5ae958.cells[loc1c].elev + v - pz;
        if (d < -lim)
            d = -lim;
        else if (d > lim)
            d = lim;
        float am = radius * g_54db78;
        d = d - vz;
        az = d;
        if (d < -am)
            az = -am;
        else if (d > am)
            az = am;
        vz = az + vz;
        pz = pz + vz;
        cz = pz;
    } else {
        float f = (float)t;
        cz = az * f * f * const_half + vz * t + pz;
    }
    int ix = (int)((g_5ae958.cw >> 1) + cx);
    int iy = (int)((g_5ae958.ch >> 1) + cy);
    blocked = land(ix, iy, (unsigned *)&room);
    M9Proj a, b;
    a.x = cx;
    a.y = cy;
    a.z = cz;
    g_5876d0.f469ae0(&a);
    lom_cst(8, &(f0c),  ((int)a.sx));
    lom_cst(8, &(f10),  ((int)a.sy));
    lom_cst(8, &(f08),  (a.depth));
    int t1 = t + 1;
    if (mode & 1) {
        b.x = vx + cx;
        b.y = vy + cy;
    } else {
        float f = (float)t1;
        b.x = (vx - ax * f * g_54db8c) * f + px;
        b.y = (vy - ay * f * g_54db8c) * f + py;
    }
    if (mode & 4) {
        b.z = cz + vz;
    } else {
        float f = (float)t1;
        b.z = (vz - az * f * g_54db8c) * f + pz;
    }
    g_5876d0.f469ae0(&b);
    int r = -90 - (int)(atan2(a.sy - b.sy, a.sx - b.sx) * const_neg_degrees_per_radian);
    if (r < 0)
        r += 360;
    if (spr)
        ((G6Sw *)spr)->f49dc60(r, 360);
    if (oe8)
        ((G6Sw *)oe8)->f49dc60(r, 360);
    if (oe4) {
        a.z = get_map()->map_height_at(a.x, a.y);
        b.z = get_map()->map_height_at(b.x, b.y);
        g_5876d0.f469ae0(&a);
        g_5876d0.f469ae0(&b);
        int r2 = -90 - (int)(atan2(a.sy - b.sy, a.sx - b.sx) * const_neg_degrees_per_radian);
        if (r2 < 0)
            r2 += 360;
        ((G6Sw *)oe4)->f49dc60(r2, 360);
        dz = (int)a.sy - f10;
    }
}

__asm__(".weak_definition __ZTV4Cls9");
