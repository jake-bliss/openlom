#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
int G7Tb::map_same_region(int a, int b)
{
    if (f1b8 == 0)
        region_map_label_connectivity();
    if (a >= 0 && b >= 0 && a < n && b < n)
        return *(short *)(base + 4 + a * 6) == *(short *)(base + 4 + b * 6);
    return 0;
}
