#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_e.h"
void __cdecl op_startmagicproc(GameScript *vm)
{
    start_magic_proc = vm->pop_inline();
}
