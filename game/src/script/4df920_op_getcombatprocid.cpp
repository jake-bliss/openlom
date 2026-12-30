#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_e.h"
void __cdecl op_getcombatprocid(GameScript *vm)
{
    VM_PUSH_LOCALVAL(vm, 1, combat_proc_id);
}
