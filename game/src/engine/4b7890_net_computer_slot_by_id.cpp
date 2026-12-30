#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
#include "../../include/lom/types/net_player_rec.h"
int *G8N::net_computer_slot_by_id(int i)
{
    int k = v23(i - 1);
    char *e = (char *)lom_net_player(this, k);
    if (*(int *)(e + 4) == 0)
        e = 0;
    return (int *)e;
}
