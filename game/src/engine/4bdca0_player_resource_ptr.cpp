#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
#include "../../include/lom/lp64.h"
int *G8Tn::player_resource_ptr(int i, int kind)
{
    lom_iptr base;
    switch (kind) {
    case 0:
        base = LOM_P2I(this) + ( 3372 );
        break;
    case 1:
        base = LOM_P2I(this) + ( 3392 );
        break;
    case 2:
        base = LOM_P2I(this) + ( 3412 );
        break;
    default:
        return 0;
    }
    if (i >= 0 && i < 5)
        return LOM_I2P(int *, base + i * 4);
    return 0;
}
