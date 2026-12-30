#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/game/items/artifacts.h"
void __stdcall net_send_wield_artifact(Entity *a, int v1, int v2, int v3)
{
    G1DPkt m;
    ((G1DPktInit *)&m)->f48cc70(0x1e);
    m.w15 = lom_cld(8, &(a->id));
    m.w19 = v1;
    m.w1d = v2;
    m.w21 = v3;
    ((G1DPktSink *)&g_584ae8)->f489b70(&m);
}
