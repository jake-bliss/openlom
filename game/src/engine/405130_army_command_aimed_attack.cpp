#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/army_orders.h"
#include "../../include/lom/types/army_unit.h"
int __stdcall army_command_aimed_attack(Entity *a, Entity *b)
{
    if ((~a->flags & 0x100) != 0 && (~b->flags & 0x100) != 0 && a->owner != b->owner) {
        if (g_state.f47c9e0_u(a->owner) == 0 || g_rec_5a8078[local_player_record_index].state != 3 || PF(a, int, 200) != 0x12 || PF(a, int, 208) != b->id) {
            int id = b->id;
            ((ArmyUnit *)a)->command = 0x12;
            PF(a, char, 377) = 0;
            ((ArmyUnit *)a)->command_arg = (short)id;
            return 1;
        }
    }
    return 0;
}
