#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w3a4.h"
void __cdecl op_maxunittypes(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    int a;
    if (!vmc_dec_int(&v, &a)) {
        vm->throw_error(0xe);
        return;
    }
    if (!((B524100 *)&g_5cd2ec)->unit_type_table_alloc(a))
        vm->set_error_message(g_574134);
}
