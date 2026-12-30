#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4c3.h"
void __cdecl op_dialogposition(GameScript *vm)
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
        char *o = (char *)g_dialog_reg.lookup(d);
        if (o == 0) {
            vm->set_error_message(g_55c39c);
            return;
        }
        if (((W4c3B490290 *)o)->dialog_set_position(b, a) == 0)
            vm->set_error_message(g_55c440);
    }
    return;
bad:
    vm->raise_error(0xe);
}
