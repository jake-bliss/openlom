#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_e.h"
void __cdecl op_setfinishcombatproc(GameScript *vm)
{
    finish_combat_proc = vm->pop_inline();
}
