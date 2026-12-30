#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/army_orders.h"
#include "../../include/lom/types/c_g5pktd.h"
#include "../../include/lom/types/army_unit.h"
struct G1AQr76 {
    int f489b70(void *) __asm__("__ZN10D3Ph489b7015net_packet_sendEP10D3Pk489b70");
};
int __stdcall army_send_distract_army_xy(int a, int b, int x, int y)
{
    G1APkt m;
    if (g_state.find(a, 0) == 0) return 0;
    Entity *e = g_state.find(b, 0);
    if (e == 0) return 0;
    int loc = g_state.map.loc_index(x, y);
    int path = ((ArmyUnit *)e)->army_tu_413530(loc);
    if (path == -1) return 0;
    ((G5PktD *)&m)->packet_init_with_type(0x44);
    m.w15 = a;
    m.w1d = b;
    m.w21 = path;
    m.w19 = 0x10;
    m.b25 = 0;
    return ((G1AQr76 *)&g_res)->f489b70(&m);
}
