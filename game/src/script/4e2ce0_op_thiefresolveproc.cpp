#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_e.h"
void __cdecl op_thiefresolveproc(GameScript *vm)
{
    army_thief_resolve_proc = vm->pop_inline();
}
