#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct O4a6180 {
    int map_view_pick_tile_at_point(int a, int b, int *c) __asm__("__ZN4N5Vw27map_view_pick_tile_at_pointEiiPi");
};
extern O4a6180 g_5876d0;
struct MapX4a6180 : Map {
    int map_loc_at_screen(int a, int b);
};
int MapX4a6180::map_loc_at_screen(int a, int b)
{
    if (cells_count == 0)
        return -1;
#ifdef __LP64__
    int c[2];
    c[0] = a;
    c[1] = b;
    int v = g_5876d0.map_view_pick_tile_at_point(a, b, c);
    return loc_index(v % cw + (c[0] >> 8), v / cw + (c[1] >> 8));
#else
    int v = g_5876d0.map_view_pick_tile_at_point(a, b, &a);
    return loc_index(v % cw + (a >> 8), v / cw + (b >> 8));
#endif
}
