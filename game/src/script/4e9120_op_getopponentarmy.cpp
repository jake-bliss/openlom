#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/machine.h"
void __cdecl op_getopponentarmy(GameScript *vm)
{
    if (combat_attacker_player == g_5577c8) {
        VM_PUSH_LOCALVAL(vm, 1, -5);
    } else {
        VM_PUSH_LOCALVAL(vm, 1, -4);
    }
}
