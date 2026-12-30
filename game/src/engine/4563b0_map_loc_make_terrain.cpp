#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct G3GSlots {
    int f455640(int) __asm__("__ZN9G3ASlots510slots5_getEi");
};
extern G3GSlots g_5ae8e8;
extern GameState g_5aa12c;
struct G3GMapx : Map {
    void map_loc_make_terrain(int x, int y, int v);
};
void G3GMapx::map_loc_make_terrain(int x, int y, int v)
{
    int ww;
    if (-1 < x && (ww = lw, x < ww) && -1 < y && y < lh) {
        int t = g_5ae8e8.f455640(v);
        g_5aa12c.map_add_tree(x, y, t);
        int i = y * ww + x;
        locs[i].flags |= 0x801000;
        locs[i].flags &= 0xffe3ffff;
        locs[i].flags |= 0x100000;
        locs[i].flags |= 0x40000;
    }
}
