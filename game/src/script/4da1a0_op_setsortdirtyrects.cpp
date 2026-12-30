#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_e.h"
void __cdecl op_setsortdirtyrects(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    if (!vmc_dec_int(&v, &ui_sort_dirty_rects)) {
        vm->throw_error(0xe);
        return;
    }
}
