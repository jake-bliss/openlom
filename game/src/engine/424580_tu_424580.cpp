#include "../../include/lom/unit.h"
#include "../../include/lom/game/army/turn_lists.h"
void G1CGS::f424580(int *id)
{
    G1CArmyC *a = (G1CArmyC *)lookup_army(*id, 0x2f);
    if (a == 0)
        return;
    a->army_exit_site();
}
