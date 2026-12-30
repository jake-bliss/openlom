#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
int __stdcall send_add_unit_packet(int a, int b, int idx, int d)
{
    G5Pkt m;
    ((G5PktInit *)&m)->f48cc40();
    char *u;
    if (idx >= 0 && idx < g_5cd2f0 && g_5cd2f4 != 0)
        u = g_5cd2f4 + ((lom_ix(idx * 1000) - 0) / 1000 * 1104 + 0);
    else
        u = 0;
    if (u == 0)
        return 0;
    m.w15 = a;
    m.w21 = idx;
    m.kind = 3;
    m.w19 = b;
    m.w1d = d;
    m.w25 = -1;
    return ((G5PktSink *)&g_res)->f489b70(&m);
}
