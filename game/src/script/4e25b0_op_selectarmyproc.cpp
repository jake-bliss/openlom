#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_e.h"
void __cdecl op_selectarmyproc(GameScript *vm)
{
    select_army_proc = vm->pop_inline();
}
