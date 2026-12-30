#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_e.h"
void __cdecl op_executeprisonerproc(GameScript *vm)
{
    script_execute_prisoner_proc = vm->pop_inline();
}
