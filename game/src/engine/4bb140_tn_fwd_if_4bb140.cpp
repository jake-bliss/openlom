#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
#include "../../include/lom/lp64.h"
void G8Tn::f4bb140(LOM_VPI a)
{
    if (player_is_local() != 0)
        ((G8Q8 *)((char *)this + (8008)))->f51f440(a);
}
