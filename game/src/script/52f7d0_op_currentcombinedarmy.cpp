#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/machine.h"
void __cdecl op_currentcombinedarmy(GameScript *vm)
{
    int x = g_5a7d90[local_player_record_index].f0;
    if (x == combat_attacker_player) {
        VM_PUSH_LOCALVAL(vm, 1, -4);
    } else if (x == combat_defender_player) {
        VM_PUSH_LOCALVAL(vm, 1, -5);
    } else {
        VM_PUSH_LOCALVAL(vm, 1, -1);
    }
}
