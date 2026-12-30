#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/machine.h"
void __cdecl op_currentturn(GameScript *vm)
{
    ScriptValue v;
    v.i = current_turn;
    v.tag = 1;
    vm_push_valarg(vm, v);
}
