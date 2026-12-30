#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
#ifdef __LP64__
#define LOM_RT int
#define LOM_RETURN return
#else
#define LOM_RT void
#define LOM_RETURN
#endif
LOM_RT __stdcall g7_4a61e0(int a, int b)
{
#ifdef __LP64__
    int c[2];
    c[0] = a;
    c[1] = b;
    return g_5876d0.map_view_pick_tile_at_point(a, b, c);
#else
    g_5876d0.map_view_pick_tile_at_point(a, b, &a);
#endif
}
