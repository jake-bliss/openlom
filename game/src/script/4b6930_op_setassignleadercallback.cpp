#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/machine.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/game/script/ops_d.h"
void __cdecl op_setassignleadercallback(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    assign_leader_callback.tag = v.tag;
    LOM_SVW(assign_leader_callback, LOM_SVV(v));
}
