#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
int G8N::net_local_computer_id()
{
    return G2C(int, 272) < 2 ? 1 : G2C(int, 304);
}
