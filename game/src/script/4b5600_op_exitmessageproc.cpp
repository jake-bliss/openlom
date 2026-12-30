#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/machine.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/game/script/ops_d.h"
void __cdecl op_exitmessageproc(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    exit_message_proc.tag = v.tag;
    LOM_SVW(exit_message_proc, LOM_SVV(v));
}
