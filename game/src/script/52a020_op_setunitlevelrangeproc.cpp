#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_f.h"
void __cdecl op_setunitlevelrangeproc(GameScript *vm)
{
    unit_level_range_proc = vm->pop_inline();
}
