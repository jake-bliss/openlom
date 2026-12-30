#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/machine.h"
void __cdecl op_getmaxspells(GameScript *vm)
{
    ScriptValue v;
    v.i = spell_count;
    v.tag = 1;
    vm_push_valarg(vm, v);
}
