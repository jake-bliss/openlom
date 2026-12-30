#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
int G9St::scenario_apply_select(int *p)
{
    w4fb4 = *p;
    int *r = &g_rec_5a8078[0].state;
    if (r[local_player_record_index * 0x100] != 1)
        g_res.scene_switch_5000f0(1);
    return 1;
}
