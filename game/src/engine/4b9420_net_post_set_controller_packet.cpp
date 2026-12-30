#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
extern int current_player;
int G8Cn::net_post_set_controller_packet(int a, int b)
{
    G5Pkt m;
    ((G5PktInit *)&m)->f48cc70(0x21);
    m.w15 = b;
    m.w19 = a;
    m.w1d = current_player;
    ((G5PktSink *)&g_res)->f489b70(&m);
    return 1;
}
