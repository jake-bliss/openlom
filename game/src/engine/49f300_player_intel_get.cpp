#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
int G7Att::player_intel_get(int i)
{
    if (i >= 0 && i < 10)
        return v[i];
    return 0;
}
