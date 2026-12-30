#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_e.h"
void __cdecl op_newlocationproc(GameScript *vm)
{
    new_location_proc = vm->pop_inline();
}
