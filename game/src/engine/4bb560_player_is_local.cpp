#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
int G8Tn::player_is_local()
{
    int h;
    if (network_session != 0)
        h = network_session->net_local_computer_id();
    else
        h = 1;
    if (G2C(int, 5924) != h) {
        if (((G8Rk *)&g_res)->f48a400() != 0)
            return 0;
    }
    return 1;
}
