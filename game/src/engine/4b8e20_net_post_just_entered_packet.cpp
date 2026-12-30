#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
extern int g_5aa134, g_5aa138, g_5aa13c, g_5aa140;
void __stdcall net_post_just_entered_packet(int a)
{
    G5Pkt m;
    ((G5PktInit *)&m)->f48cc70(0x4e);
    m.w15 = a;
    m.w19 = g_5aa134;
    m.w1d = g_5aa138;
    m.w21 = g_5aa13c;
    m.w25 = g_5aa140;
    ((G5PktSink *)&g_res)->f489b70(&m);
}
