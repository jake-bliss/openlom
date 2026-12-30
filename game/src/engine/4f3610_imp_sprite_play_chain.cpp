#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/containers.h"
int G10Ob::imp_sprite_play_chain()
{
    int r = 0;
    if (imp_sprite_tick_by_time()) {
        f4f3110(G2C(unsigned char *, 80)[4]);
        r = 1;
    }
    return r;
}
