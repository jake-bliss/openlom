#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
void G12Cb::sel_post_packet_54(int a)
{
    G5Pkt m;
    ((G12Pk *)&m)->f48cc40();
    m.kind = 0x54; m.w15 = a;
    ((G12Sink *)&g_584ae8)->f489b70(&m);
}
