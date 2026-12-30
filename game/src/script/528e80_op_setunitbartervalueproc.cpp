#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_f.h"
void __cdecl op_setunitbartervalueproc(GameScript *vm)
{
    unit_barter_value_proc = vm->pop_inline();
}
