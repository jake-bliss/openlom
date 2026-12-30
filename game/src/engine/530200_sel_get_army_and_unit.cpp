#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
#include "../../include/lom/lp64.h"
int G12Z7::sel_get_army_and_unit(int **pp, int *pi)
{
    int *r = ((G12Z7 *)((char *)this + *(int *)((char *)this + (145464)) * 0x400 + (145468)))->sel_find_current_army();
    int i;
    *pp = r;
    if (r == 0)
        return 0;
    i = (LOM_I2P(G12Z7 *, LOM_P2I(&g_5a7d90) + local_player_record_index * 0x400))->f52c8a0();
    *pi = i;
    return i >= 0;
}
