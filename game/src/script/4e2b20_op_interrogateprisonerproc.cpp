#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_e.h"
void __cdecl op_interrogateprisonerproc(GameScript *vm)
{
    script_interrogate_prisoner_proc = vm->pop_inline();
}
