#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4c3.h"
void __cdecl op_combinecontainerspots(GameScript *vm)
{
    int a, b, c, d;
    float f;
    ScriptValue p = vm->pop_inline();
    if (!vmc_dec_int(&p, &a))
        goto bad;
    {
        ScriptValue q = vm->pop_inline();
        if (!script_value_decode(&q, &b, &c, &f)) {
            vm->throw_error(0xe);
            return;
        }
    }
    {
        ScriptValue r = vm->pop_inline();
        if (!vmc_dec_int(&r, &d))
            goto bad;
    }
    {
        char *o = ((B4927f0 *)imp_table)->graphic_get_container(d);
        if (o == 0) {
            vm->set_error_message(g_557a08);
            return;
        }
        if (((W4c3B46E970 *)o)->f46e970(b, a) == 0)
            vm->set_error_message(g_5579f4);
    }
    return;
bad:
    vm->raise_error(0xe);
}
