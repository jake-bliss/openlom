#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_e.h"
void __cdecl op_freeprisonerproc(GameScript *vm)
{
    script_free_prisoner_proc = vm->pop_inline();
}
