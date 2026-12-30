#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
void __stdcall send_paint_elevation_packet(int a, int b, int c)
{
    G5Pkt m;
    ((G5PktInit *)&m)->f48cc40();
    m.w15 = a;
    m.w19 = b;
    m.kind = 0x23;
    m.w1d = c;
    ((G5PktSink *)&g_res)->f489b70(&m);
}
