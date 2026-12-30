#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_e.h"
void __cdecl op_selectnothingproc(GameScript *vm)
{
    script_user_procs = vm->pop_inline();
}
