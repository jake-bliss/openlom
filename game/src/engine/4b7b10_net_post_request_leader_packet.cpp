#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
int __stdcall net_post_request_leader_packet(int a, int b)
{
    G5Pkt m;
    ((G5PktInit *)&m)->f48cc70(0x48);
    m.w15 = a;
    m.w19 = b;
    return ((G5PktSink *)&g_res)->f489b70(&m);
}
