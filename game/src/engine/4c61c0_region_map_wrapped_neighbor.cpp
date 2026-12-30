#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap16146.h"

#include "../../include/lom/game/map/terrain.h"
int G9Tm::region_map_wrapped_neighbor(int pos, int dir)
{
    int w = a4;
    int x = pos % w;
    x += g_55d9b8[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5626296 + lom_ix(dir) * 4) - 5629228) / 4)];
    int y = pos / w;
    y += g_55d9d8[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5626328 + lom_ix(dir) * 4) - 5629260) / 4)];
    if (x < 0)
        x += w;
    else if (x >= w)
        x -= w;
    if (y < 0)
        return (y + a8) * w + x;
    if (y >= a8)
        y -= a8;
    return y * w + x;
}
