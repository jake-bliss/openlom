#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/machine.h"
#include "../../include/lom/game/script/ops_d.h"
void __cdecl op_numcomputers(GameScript *vm)
{
    int r;
    if (!network_session || (r = network_session->num_computers) < 1)
        r = 1;
    ScriptValue o;
    o.tag = 1;
    o.i = r;
    vm_push_valarg(vm, o);
}
