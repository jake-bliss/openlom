#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
extern const char player_msg_control_switched[];
void G8Tn::player_set_controller(int a)
{
    char buf[300];
    f53a090(buf, player_msg_control_switched, G2C(int, 5872), G2C(int, 5924), a);
    if (network_session != 0)
        network_session->f5047d0(buf);
    G2C(int, 5924) = a;
}
