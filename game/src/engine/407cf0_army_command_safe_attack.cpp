#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/combat_time.h"
#include "../../include/lom/types/army_unit.h"
int __stdcall army_command_safe_attack(int a, int b)
{
    ArmyUnit *o = g_state.find_unit(a, 0);
    if (o == 0)
        return 0;
    if (g_state.find_unit(b, 0) == 0)
        return 0;
    o->command_arg = (short)b;
    o->command = 3;
    o->fc1 = 0;
    return 1;
}
