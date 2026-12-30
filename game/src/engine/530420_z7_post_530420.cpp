#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
int G12Z7::f530420()
{
    int *p = sel_find_current_army();
    if (p == 0)
        return 0;
    ((G12Cb *)&g_5aa12c)->sel_post_packet_54(p[(20)]);
    return 1;
}
