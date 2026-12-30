#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_e.h"
void __cdecl op_setdoknockoutprisonercallback(GameScript *vm)
{
    knockout_prisoner_callback = vm->pop_inline();
}
