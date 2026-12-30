#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/army_orders.h"
#include "../../include/lom/types/army_unit.h"
int __stdcall army_command_set_move_arg(Entity *a, short v)
{
    ((ArmyUnit *)a)->command = 8;
    PF(a, char, 377) = 0;
    ((ArmyUnit *)a)->command_arg = v;
    return 1;
}
