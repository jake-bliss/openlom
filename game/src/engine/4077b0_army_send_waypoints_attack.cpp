#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/army_orders.h"
#include "../../include/lom/types/c_g5pktd.h"
struct G1AQr78 {
    int f489b70(void *) __asm__("__ZN10D3Ph489b7015net_packet_sendEP10D3Pk489b70");
};
struct G1AQp78 {
    void f407480(int *, unsigned) __asm__("__ZN7G1APath20army_path_set_pointsEPKvi");
};
unsigned __stdcall army_send_waypoints_attack(int a, int b, int *pts, unsigned n)
{
    G1APkt m;
    unsigned u = (unsigned)g_state.find(a, 0);
    if (u == 0) return u;
    u = (unsigned)g_state.find(b, 0);
    if (u == 0) return u;
    ((G5PktD *)&m)->packet_init_with_type(0x44);
    m.w15 = a;
    m.w1d = b;
    m.w21 = -1;
    ((G1AQp78 *)m.body)->f407480(pts, n);
    m.w19 = 0xe;
    m.b25 = 0;
    return ((G1AQr78 *)&g_res)->f489b70(&m);
}
