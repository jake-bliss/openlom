#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
int G5Arr::help_panels_add(int v)
{
    G5E12 e;
    int i = cnt;
    if (i >= cap)
        return -1;
    if (p == 0)
        return -1;
    e.a = v;
    e.b = 1;
    p[i] = e;
    cnt = cnt + 1;
    return i;
}
