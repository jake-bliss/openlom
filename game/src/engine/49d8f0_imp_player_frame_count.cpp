#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
#include "../../include/lom/lp64.h"
int G6Sw::imp_player_frame_count()
{
    if (a20 && a24) {
        if ((*LOM_I2P(unsigned char *, a24) & 7) == 4)
            return (LOM_I2P(G6Sb *, a20))->m * 2 - 1;
        return (LOM_I2P(G6Sb *, a20))->m;
    }
    return 0;
}
