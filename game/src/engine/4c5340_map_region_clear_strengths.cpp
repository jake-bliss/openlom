#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
void G9Sc::map_region_clear_strengths()
{
    for (int i = 0; i < 16; i++) {
        v0[i] = 0;
        v1[i] = 0;
        v2[i] = 0;
        v3[i] = 0;
        v4[i] = 0;
    }
}
