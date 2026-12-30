#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
extern "C" __declspec(dllimport) unsigned __stdcall timeGetTime(void);
#include "../../include/lom/direct.h"
extern unsigned g_58441c;
struct G5NetU { int net_count_active_computers() __asm__("__ZN3G8N26net_count_active_computersEv"); };
void send_heartbeat_packet(void)
{
    if (network_session != 0) {
        int n = ((G5NetU *)network_session)->net_count_active_computers();
        if (1 < n) {
            unsigned t = timeGetTime();
            if (t - 0xfa > g_58441c) {
                G5Pkt m;
                ((G5PktInit *)&m)->f48cc70(0x50);
                int v = network_session != 0 ? network_session->net_local_computer_id() : 1;
                m.w19 = net_tick;
                m.w15 = v;
                ((G5PktSink *)&g_res)->f489b70(&m);
                g_58441c = t;
            }
        }
    }
}
