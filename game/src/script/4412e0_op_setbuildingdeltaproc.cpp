#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_c.h"
void __cdecl op_setbuildingdeltaproc(GameScript *vm)
{
    building_delta_proc = vm->pop_inline();
}
