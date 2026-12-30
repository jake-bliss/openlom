#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_f.h"
void __cdecl op_geteventtype(GameScript *vm)
{
    ScriptValue v;
    v.i = ai_event_type;
    v.tag = 1;
    vm_push_valarg(vm, v);
}
