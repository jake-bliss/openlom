#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_f.h"
void __cdecl op_geteventarmy(GameScript *vm)
{
    ScriptValue v;
    v.i = event_army;
    v.tag = 1;
    vm_push_valarg(vm, v);
}
