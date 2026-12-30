#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/containers.h"
int G10Ob::imp_sprite_play_once()
{
    int r = 0;
    if (imp_sprite_tick_by_time()) {
        G2C(int, 60) |= 8;
        r = 1;
    }
    return r;
}
