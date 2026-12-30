#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2c.h"
void __cdecl op_setbargraph(GameScript *vm)
{
    ScriptValue a = vm->pop_inline();
    int val;
    if (!vmc_dec_int(&a, &val)) {
        vm->throw_error(0xe);
        return;
    }
    ScriptValue b = vm->pop_inline();
    int id;
    if (!vmc_dec_int(&b, &id)) {
        vm->throw_error(0xe);
        return;
    }
    int *p = ((B4927c0 *)imp_table)->graphic_get_bargraph(id);
    if (p == 0) {
        vm->set_error_message(g_555fc8);
        return;
    }
    p[(8)] = val;
}
