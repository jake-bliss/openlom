#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_e.h"
void __cdecl op_tortureprisonerproc(GameScript *vm)
{
    script_torture_prisoner_proc = vm->pop_inline();
}
