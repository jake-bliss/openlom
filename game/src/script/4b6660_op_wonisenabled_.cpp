#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/machine.h"
#include "../../include/lom/game/script/ops_d.h"
void __cdecl op_wonisenabled_q(GameScript *vm)
{
    ScriptValue o;
    o.tag = 1;
    o.i = won_enabled_flag ? 0 : -1;
    vm_push_valarg(vm, o);
}
