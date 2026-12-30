#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_f.h"
void __cdecl op_setunitcostproc(GameScript *vm)
{
    unit_cost_proc = vm->pop_inline();
}
