#include "../../include/lom/unit.h"
#include "../../include/lom/game/army/turn_lists.h"
int G1CArmyC::army_unit_current_terra_spell(int i)
{
    Player *pl = (owner < 0 || owner >= 16) ? 0 : &g_state.players[owner];
    if (pl == 0)
        return -1;
    return ((G1CSlotP *)&slots[i])->f529600(pl);
}
