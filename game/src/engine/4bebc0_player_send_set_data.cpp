#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
void __stdcall player_send_set_data(int a, int b, int c, int d)
{
    G5Pkt m;
    ((G5PktInit *)&m)->f48cc40();
    m.w15 = a;
    m.w19 = b;
    m.kind = 0x2a;
    m.w1d = c;
    m.w21 = d;
    ((G5PktSink *)&g_res)->f489b70(&m);
}
