#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
int __stdcall send_autoplay_packet(void)
{
    G5Pkt m;
    ((G5PktInit *)&m)->f48cc70(0x60);
    m.w15 = 1;
    ((G5PktSink *)&g_res)->f489b70(&m);
    return 1;
}
