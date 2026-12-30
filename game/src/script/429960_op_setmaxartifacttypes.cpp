#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w3a1.h"
void __cdecl op_setmaxartifacttypes(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    int a;
    if (!vmc_dec_int(&v, &a)) {
        vm->throw_error(0xe);
        return;
    }
    if (!((B427c20 *)g_5cd340)->art_type_table_alloc(a))
        vm->set_error_message(g_555dcc);
}
