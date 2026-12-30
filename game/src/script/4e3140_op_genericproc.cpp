#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_e.h"
void __cdecl op_genericproc(GameScript *vm)
{
    generic_event_proc = vm->pop_inline();
}
