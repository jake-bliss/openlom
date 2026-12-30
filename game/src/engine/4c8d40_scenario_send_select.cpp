#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
void __stdcall scenario_send_select(int v)
{
    G5Pkt m;
    ((G5PktInit *)&m)->f48cc70(0x4b);
    int t = v;
    m.w15 = t;
    ((G5PktSink *)&g_584ae8)->f489b70(&m);
}
