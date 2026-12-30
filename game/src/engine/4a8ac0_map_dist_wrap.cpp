#include "../../include/lom/unit.h"
#include <stdlib.h>
#include "../../include/lom/game/map/map_engine.h"
int G7Map::map_dist_wrap(int a, int b, int *px, int *py)
{
    int dx = a % lw - b % lw;
    dx = abs(dx);
    int dy = a / lw - b / lw;
    dy = abs(dy);
    *px = 0;
    *py = 0;
    if (wrap) {
        if (dx > lw - dx) {
            *px = 1;
            dx = lw - dx;
        }
        if (dy > lh - dy) {
            *py = 1;
            dy = lh - dy;
        }
    }
    if (dx >= dy)
        dy = dx;
    return dy;
}
