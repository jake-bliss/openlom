#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/game/items/artifacts.h"
void __stdcall net_send_transfer_artifact(Entity *a, int v, Entity *b, int p4, int p5, int p6)
{
    G1DPkt m;
    ((G1DPktInit *)&m)->f48cc70(0x1c);
    m.w15 = lom_cld(8, &(a->id));
    m.w19 = v;
    m.w1d = lom_cld(8, &(b->id));
    m.w21 = p4;
    m.w25 = p5;
    m.w29 = p6;
    ((G1DPktSink *)&g_584ae8)->f489b70(&m);
}
