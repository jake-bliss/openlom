#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_f.h"
void __cdecl op_setinfectproc(GameScript *vm)
{
    infect_proc = vm->pop_inline();
}
