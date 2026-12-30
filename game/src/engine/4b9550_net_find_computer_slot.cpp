#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
#include "../../include/lom/types/net_player_rec.h"
int G8N::net_find_computer_slot(int v)
{
    int i = 0;
    for (; i < 4; i++)
        if (v == lom_net_player(this, i + 1)->dpid)
            return i + 1;
    return 0;
}
