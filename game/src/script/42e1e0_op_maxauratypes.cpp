#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2b.h"
void __cdecl op_maxauratypes(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    int id;
    if (!vmc_dec_int_tp(v.tag, v.i, &id)) {
        vm->throw_error(0xe);
        return;
    }
    if (!((B42e080 *)g_5cd334)->aura_type_table_alloc(id))
        vm->set_error_message(g_555ea0);
}
