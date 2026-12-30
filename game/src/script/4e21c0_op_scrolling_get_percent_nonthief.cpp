#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_e.h"
void __cdecl op_scrolling_get_percent_nonthief(GameScript *vm)
{
    scrolling_percent_nonthief_proc = vm->pop_inline();
}
