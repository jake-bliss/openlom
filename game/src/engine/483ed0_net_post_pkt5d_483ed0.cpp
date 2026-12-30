#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
extern int g_583ad4;
extern int net_file_checksum;
struct G5GsM : GameState { int net_post_pkt5d_483ed0(); };
int G5GsM::net_post_pkt5d_483ed0()
{
    G5Pkt m;
    ((G5PktInit *)&m)->f48cc70(0x5d);
    int v;
    if (network_session != 0)
        v = network_session->net_local_computer_id();
    else
        v = 1;
    m.w15 = v;
    m.w19 = g_583ad4;
    m.w1d = net_file_checksum;
    ((G5PktSink *)&g_res)->f489b70(&m);
    return 1;
}
