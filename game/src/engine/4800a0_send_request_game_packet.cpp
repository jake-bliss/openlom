#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
int __cdecl send_request_game_packet()
{
    G5Pkt m;
    ((G5PktInit *)&m)->f48cc40();
    int same;
    if (network_session != 0) {
        int v = network_session->f390;
        same = v == network_session->net_local_computer_id();
    } else {
        same = 1;
    }
    if (same) {
        if (network_session != 0)
            network_session->f5047d0("host requested game - ignored request\r\n");
        return 0;
    }
    m.kind = 0x20;
    int w = network_session ? network_session->net_local_computer_id() : 1;
    m.w15 = w;
    return ((G5PktSink *)&g_res)->f489b70(&m);
}
