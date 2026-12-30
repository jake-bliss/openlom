#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
void __stdcall send_set_unit_commander_packet(int a, int b, int c)
{
    G5Pkt m;
    ((G5PktInit *)&m)->f48cc70(6);
    m.w15 = a;
    m.w19 = b;
    
    m.w1d = c;
    ((G5PktSink *)&g_res)->f489b70(&m);
}
