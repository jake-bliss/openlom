#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
extern unsigned g_55b578;
extern int g_583574, net_frame_bound, g_58358c, g_583588, g_5835e4, g_5cc9d8;
struct G5NetV { int net_count_active_computers() __asm__("__ZN3G8N26net_count_active_computersEv"); };
void net_rate_48a590(void)
{
    int n;
    if (network_session != 0)
        n = ((G5NetV *)network_session)->net_count_active_computers();
    else
        n = 1;
    if (n < 2 || g_583574 != 0) {
        g_55b578 = 1;
    } else if (net_frame_bound - net_tick == 0) {
        g_58358c++;
        if (g_5835e4 != 0)
            g_583588++;
        g_5835e4 = 0;
        g_55b578 = g_58358c / g_583588;
    } else {
        if (g_5835e4 == 0)
            g_583588++;
        g_5835e4 = 1;
        g_55b578 = g_58358c / g_583588;
    }
    int c = g_5cc9d8;
    unsigned t = 1000 / (c >= 1 ? c : 1);
    unsigned m = g_55b578;
    g_55b578 = m;
    if (m >= t)
        g_55b578 = 1000 / (c >= 1 ? c : 1);
    if (g_55b578 < 1)
        g_55b578 = 1;
}
