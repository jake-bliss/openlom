#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
void __stdcall player_send_set_leader(int a, int b)
{
    G5Pkt m;
    ((G5PktInit *)&m)->f48cc70(0x47);
    m.w15 = a;
    m.w19 = b;
    ((G5PktSink *)&g_res)->f489b70(&m);
}
