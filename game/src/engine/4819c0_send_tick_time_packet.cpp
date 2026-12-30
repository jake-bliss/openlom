#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
extern int g_583574;
int __stdcall send_tick_time_packet(int a)
{
    G5Pkt m;
    if (g_583574 == 0) {
        ((G5PktInit *)&m)->f48cc70(0x42);
        m.w15 = a;
        return ((G5PktSink *)&g_res)->f489b70(&m);
    }
    return 1;
}
