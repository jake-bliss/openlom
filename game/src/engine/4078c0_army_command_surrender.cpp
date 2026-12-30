#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/combat_time.h"
#include "../../include/lom/types/army_unit.h"
int __stdcall army_command_surrender(int a)
{
    ArmyUnit *o = g_state.find_unit(a, 0);
    if (o == 0)
        return 0;
    o->command = 0x14;
    o->fc1 = 0;
    o->command_arg = -1;
    return 1;
}
