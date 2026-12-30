#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/machine.h"
#include "../../include/lom/lp64.h"
void __cdecl op_setenterexitprogressfilenamecallbackproc(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    enter_exit_progress_filename_proc.tag = v.tag;
    LOM_SVW(enter_exit_progress_filename_proc, LOM_SVV(v));
}
