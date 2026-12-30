#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2b.h"
void __cdecl op_maxreferencepalettes(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    int id;
    if (!vmc_dec_int_tp(v.tag, v.i, &id)) {
        vm->throw_error(0xe);
        return;
    }
    if (!((B4b9d60 *)g_5cd34c)->sprite_ref_palette_array_alloc(id))
        vm->set_error_message(g_55d5e4);
}
