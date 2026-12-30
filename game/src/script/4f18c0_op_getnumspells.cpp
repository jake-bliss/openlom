#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/machine.h"
extern int spell_table;
void __cdecl op_getnumspells(GameScript *vm)
{
    ScriptValue v;
    v.i = spell_table;
    v.tag = 1;
    vm_push_valarg(vm, v);
}
