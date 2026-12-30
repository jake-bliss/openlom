#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
extern unsigned g_5d2ca4;
extern unsigned g_5843e0;
unsigned __cdecl f53a110(void);
struct __attribute__((aligned(8))) G5NetC2 {
    char p0[0x390];
    char lom_gap_0[16]; int f390;
    int net_local_computer_id() __asm__("__ZN3G8N21net_local_computer_idEv");
};
int send_start_game_seed_packet(void)
{
    G5Pkt m;
    int same;
    if (network_session != 0) {
        int a = ((G5NetC2 *)network_session)->f390;
        int b = ((G5NetC2 *)network_session)->net_local_computer_id();
        same = a == b;
    } else {
        same = 1;
    }
    if (same) {
        ((G5PktInit *)&m)->f48cc70(0x4c);
        unsigned v = g_5d2ca4;
        if (v == 0)
            v = f53a110();
        m.w15 = v;
        g_5843e0 = v;
        ((G5PktSink *)&g_res)->f489b70(&m);
    }
    return 1;
}
