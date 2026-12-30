#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/barter.h"
G2aBItem *G2aBarter::barter_item_for_current_player(int a, int b)
{
    int cur = local_player_record_index;
    return barter_item_slot(g_5a7d90[cur].f0, a, b);
}
