#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_e.h"
void __cdecl op_selectvillageproc(GameScript *vm)
{
    script_select_village_proc = vm->pop_inline();
}
