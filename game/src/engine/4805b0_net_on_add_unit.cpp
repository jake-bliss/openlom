#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
void G5Gs::net_on_add_unit(int *p)
{
    int idx = (LOM_UNSHIFTED("src/eng/4805b0_net_on_add_unit.cpp:4: []: object of unknown layout"), p[3]);
    char *u;
    if (idx >= 0 && idx < g_5cd2f0 && g_5cd2f4 != 0)
        u = g_5cd2f4 + ((lom_ix(idx * 1000) - 0) / 1000 * 1104 + 0);
    else
        u = 0;
    int t;
    ((GsQ *)this)->f480130(p[0], (LOM_UNSHIFTED("src/eng/4805b0_net_on_add_unit.cpp:11: []: object of unknown layout"), p[1]), (LOM_UNSHIFTED("src/eng/4805b0_net_on_add_unit.cpp:11: []: object of unknown layout"), p[2]), idx, *(int *)(u + (312)), (LOM_UNSHIFTED("src/eng/4805b0_net_on_add_unit.cpp:11: []: object of unknown layout"), p[4]), *(int *)(u + (308)), &t, (int *)&p, 0, -1);
}
