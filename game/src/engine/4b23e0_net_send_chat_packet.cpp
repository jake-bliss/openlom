#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
void G7Pk::net_send_chat_packet()
{
    G5Pkt pkt;
    ((G5PktInit *)&pkt)->f48cc40();
    pkt.kind = 0x53;
    pkt.w15 = w130;
    pkt.w19 = w134;
    f53a090((char *)&pkt.w1d, str_format_s, s138);
    ((G5PktSink *)&g_584ae8)->f489b70(&pkt);
}
