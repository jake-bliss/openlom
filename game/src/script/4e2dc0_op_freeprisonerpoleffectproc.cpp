#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_e.h"
void __cdecl op_freeprisonerpoleffectproc(GameScript *vm)
{
    army_free_prisoner_pol_effect_proc = vm->pop_inline();
}
