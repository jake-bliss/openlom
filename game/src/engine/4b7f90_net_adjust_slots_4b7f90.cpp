#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
extern char net_multiplayer_options[];
struct G8Rm { int f48a400() __asm__("__ZN6G5GsAW13net_game_roleEv"); };
void G8Cn::f4b7f90()
{
    int b;
    if (network_session != 0) {
        int t = network_session->f390;
        b = t == network_session->net_local_computer_id();
    } else
        b = 1;
    if (b) {
        if (((G8Rm *)&g_res)->f48a400() == 0) {
            int c;
            if (network_session != 0)
                c = ((G8N *)network_session)->net_count_active_computers();
            else
                c = 1;
            int x = 2 - c;
            x &= (x < 0) - 1;
            ((G8Sl *)&net_multiplayer_options)->net_option_set_min(1, x, 0);
            ((G8Sl *)&net_multiplayer_options)->net_option_set_max(1, 8 - c, 1);
        }
    }
}
