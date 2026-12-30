#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/machine.h"
#include "../../include/lom/lp64.h"
void __cdecl op_setquestresetproc(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    quest_reset_proc.tag = v.tag;
    LOM_SVW(quest_reset_proc, LOM_SVV(v));
}
