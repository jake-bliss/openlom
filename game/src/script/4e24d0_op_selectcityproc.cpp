#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_e.h"
void __cdecl op_selectcityproc(GameScript *vm)
{
    script_select_city_proc = vm->pop_inline();
}
