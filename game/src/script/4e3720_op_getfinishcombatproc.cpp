#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_e.h"
void __cdecl op_getfinishcombatproc(GameScript *vm)
{
    vm_push_valarg(vm, finish_combat_proc);
}
