extern "C" void *memcpy(void *, const void *, decltype(sizeof 0));
#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
int G7GsB::net_send_options_packet()
{
    int ok;
    G5Net *n = network_session;
    if (n != 0) {
        int a = n->f390;
        int b = n->net_local_computer_id();
        ok = a == b;
    } else
        ok = 1;
    if (ok) {
        G5Pkt pkt;
        ((G5PktInit *)&pkt)->f48cc40();
        pkt.kind = 0x59;
        *(G7Cp164 *)&pkt.w15 = *(G7Cp164 *)((char *)this + (2116));
        return ((G5PktSink *)&g_584ae8)->f489b70(&pkt);
    }
    return 0;
}
