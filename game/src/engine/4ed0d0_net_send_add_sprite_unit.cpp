#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
void __stdcall net_send_add_sprite_unit(int a, int idx, int c, int d)
{
    G5Pkt m;
    ((G5PktInit *)&m)->f48cc40();
    char *u;
    if (idx < 0 || idx >= g_5cd2f0 || g_5cd2f4 == 0)
        u = 0;
    else
        u = g_5cd2f4 + ((lom_ix(idx * 1000) - 0) / 1000 * 1104 + 0);
    if (u == 0)
        return;
    m.w15 = a;
    m.w19 = idx;
    m.kind = 12;
    m.w1d = c;
    m.w21 = d;
    m.w25 = *(int *)(u + (308));
    ((G5PktSink *)&g_res)->f489b70(&m);
    return;
}
