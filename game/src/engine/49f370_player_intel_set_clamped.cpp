#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
void G7Att::player_intel_set_clamped(int i, int x, int lim)
{
    if (lim < 0 || lim > 100)
        lim = 0x32;
    if (i > -1 && i < 10) {
        if (x < lim) {
            v[i] = lim;
            return;
        }
        if (100 < x)
            x = 100;
        v[i] = x;
    }
}
