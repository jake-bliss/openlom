#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
void G7Att::player_intel_raise_to_floor(int lim)
{
    for (int i = 0; i < 5; i++) {
        if (v[i] < lim)
            v[i] = lim;
    }
    f5c = 2;
    f60 = 0;
}
