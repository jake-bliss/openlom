#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/machine.h"
#include "../../include/lom/game/script/ops_d.h"
void __cdecl op_getgametick(GameScript *vm)
{
    int x = net_tick;
    VM_PUSH_LOCALVAL(vm, 1, x);
}
