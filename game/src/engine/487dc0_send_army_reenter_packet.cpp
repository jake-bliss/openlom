#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
int __stdcall send_army_reenter_packet(unsigned a, unsigned b)
{
    G5Pkt m;
    ((G5PktInit *)&m)->f48cc70(0x56);
    m.w15 = a;
    m.w19 = b;
    ((G5PktSink *)&g_res)->f489b70(&m);
    return 1;
}
