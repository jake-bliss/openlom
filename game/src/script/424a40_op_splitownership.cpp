#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2c.h"
void __cdecl op_splitownership(GameScript *vm)
{
    ScriptValue a = vm->pop_inline();
    int x, y;
    if (!vmc_dec_int(&a, &x)) {
        vm->throw_error(0xe);
        return;
    }
    ScriptValue b = vm->pop_inline();
    if (!vmc_dec_int(&b, &y)) {
        vm->throw_error(0xe);
        return;
    }
    EngUnit *u;
    if (fetch_unit(vm, &u)) {
        if (!((B424990 *)u)->army_split_units_to_player(y, x))
            vm->set_error_message(g_555d38);
    }
}
