#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
void G7Map::map_set_view_rect(int x0, int y0, int x1, int y1)
{
    int v = (x1 - x0) + 1;
    view_w = v;
    if (v < 0)
        view_w = cw + v;
    int w = (y1 - y0) + 1;
    view_h = w;
    if (w < 0)
        view_h = ch + w;
    view_x = x0;
    if (x0 < 0)
        view_x = cw + x0;
    view_y = y0;
    if (y0 < 0)
        view_y = ch + y0;
}
