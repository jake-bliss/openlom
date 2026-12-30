#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
extern char g_5cd358[];
int G8Cn::f4b8e80(int *p)
{
    ((G8Cn *)&g_5cd358)->net_set_computer_guid(p[0], *(G8Q4 *)(p + 1));
    ((G8Cn *)&g_5cd358)->net_resync_player_setup();
    int b;
    if (network_session != 0) {
        int t = network_session->f390;
        b = t == network_session->net_local_computer_id();
    } else
        b = 1;
    if (b) {
        int c;
        if (network_session != 0)
            c = network_session->net_local_computer_id();
        else
            c = 1;
        int d;
        if (network_session != 0)
            d = network_session->net_local_computer_id();
        else
            d = 1;
        net_post_set_controller_packet(d - 1, c);
    }
    return 1;
}
