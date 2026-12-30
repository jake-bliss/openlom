#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_e.h"
void __cdecl op_getbarterproc(GameScript *vm)
{
    vm_push_valarg(vm, barter_proc);
}
