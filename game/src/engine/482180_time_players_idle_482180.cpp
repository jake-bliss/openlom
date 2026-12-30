#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
#include "../../include/lom/types/c_G8Tn.h"
struct G5PlB : G8Tn { };
struct G5Gs10 : GameState { int time_players_idle_482180(); };
int G5Gs10::time_players_idle_482180()
{
    if (g_rec_5a8078[local_player_record_index].state != 3)
        return 0;
    int a = *(int *)((char *)this + (2712));
    G5PlB *p1 = (a >= 0 && a < 16) ? (G5PlB *)((char *)this + (32256) + ((lom_ix(a * 0x1d84) - 0) / 7556 * 8384 + 0)) : 0;
    int b = *(int *)((char *)this + (5128));
    G5PlB *p2 = (b >= 0 && b < 16) ? (G5PlB *)((char *)this + (32256) + ((lom_ix(b * 0x1d84) - 0) / 7556 * 8384 + 0)) : 0;
    if (p1 == 0 || p2 == 0)
        g_res.nop_5047d0("RealTimeNetworkCombat - p1 or p2 is NULL?\r\n");
    if (p1->player_is_local() != 0 && p2->player_is_local() != 0)
        return 0;
    return 1;
}
