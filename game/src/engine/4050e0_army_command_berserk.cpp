#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/army_orders.h"
#include "../../include/lom/types/army_unit.h"
int __stdcall army_command_berserk(Entity *a, Entity *b)
{
    if ((~a->flags & 0x100) != 0 && (~b->flags & 0x100) != 0 && a->owner != b->owner) {
        int id = b->id;
        ((ArmyUnit *)a)->command = 0x15;
        PF(a, char, 377) = 0;
        ((ArmyUnit *)a)->command_arg = (short)id;
        return 1;
    }
    return 0;
}
