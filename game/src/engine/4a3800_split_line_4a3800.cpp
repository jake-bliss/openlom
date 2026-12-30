#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
#ifdef __LP64__
extern int g_lom_bolt_xstep;
extern int g_lom_bolt_ystep;
#endif
void G7Map::f4a3800(int a, int b, int c, int d)
{
#ifdef __LP64__
    g_lom_bolt_xstep = 0;
    g_lom_bolt_ystep = 0;
#endif
    int v1 = (int)(f53a110() * 80) / 0x8000;
    int x = ((c - a) >> 1) - 0x28 + a + v1;
    int v2 = (int)(f53a110() * 80) / 0x8000;
    int y = ((d - b) >> 1) - 0x28 + b + v2;
    bolt_draw_jagged(a, b, x, y);
    bolt_draw_jagged(x, y, c, d);
}
