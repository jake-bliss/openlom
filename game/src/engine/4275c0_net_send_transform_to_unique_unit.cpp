#include "../../include/lom/unit.h"
#include "../../include/lom/game/army/turn_lists.h"
#include "../../include/lom/game/items/artifacts.h"
void __stdcall net_send_transform_to_unique_unit(int a, int b)
{
    G1DPkt m;
    ((G1CPktInit0 *)&m)->f48cc40();
    m.h[4] = 0x28;
    m.w15 = a;
    m.w19 = b;
    ((G1DPktSink *)&g_584ae8)->f489b70(&m);
}
