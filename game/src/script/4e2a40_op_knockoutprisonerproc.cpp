#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_e.h"
void __cdecl op_knockoutprisonerproc(GameScript *vm)
{
    script_knockout_prisoner_proc = vm->pop_inline();
}
