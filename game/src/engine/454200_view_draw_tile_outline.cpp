#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct Pj454200 {
    void f469ae0(float *v) __asm__("__ZN8G3DLight16light_offset_posEPf");
};
extern Pj454200 g_5876d0;
void __cdecl f454030(int, int, int, int, int) __asm__("__Z25surface_draw_clipped_lineiiiii");
struct M454200 : Map {
    void view_draw_tile_outline(int x, int y, int c);
};
void M454200::view_draw_tile_outline(int x, int y, int c)
{
float v[12];
int ax, ay, bx, by, cx, cy, dx, dy;
v[0] = (float)(x - (cw >> 1));
v[1] = (float)(y - (ch >> 1));
v[2] = f4a5210_call(x, y);
g_5876d0.f469ae0(v);
ax = (int)v[3];
ay = (int)v[4];
v[0] = (float)(x - (cw >> 1) + 1);
v[1] = (float)(y - (ch >> 1));
v[2] = f4a5210_call(x + 1, y);
g_5876d0.f469ae0(v);
bx = (int)v[3];
by = (int)v[4];
v[0] = (float)(x - (cw >> 1) + 1);
v[1] = (float)(y - (ch >> 1) + 1);
v[2] = f4a5210_call(x + 1, y + 1);
g_5876d0.f469ae0(v);
cx = (int)v[3];
cy = (int)v[4];
v[0] = (float)(x - (cw >> 1));
v[1] = (float)(y - (ch >> 1) + 1);
v[2] = f4a5210_call(x, y + 1);
g_5876d0.f469ae0(v);
dx = (int)v[3];
dy = (int)v[4];
f454030(ax, ay, bx, by, c);
f454030(bx, by, cx, cy, c);
f454030(cx, cy, dx, dy, c);
f454030(dx, dy, ax, ay, c);
}
