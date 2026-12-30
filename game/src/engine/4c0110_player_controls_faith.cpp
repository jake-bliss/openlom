#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
int G8Tn::player_controls_faith(int k)
{
    int r = ((G8Gc *)&g_5aa12c)->f4c0300(k);
    return (*(int *)lom_pl_field(this, 0x15a8)) == r;
}
