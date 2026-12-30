#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2d.h"
void __cdecl op_setunitfate(GameScript *vm)
{
    int a, id, c, fx;
    float ff;
    {
        ScriptValue p = vm->pop_inline();
        if (!vmc_dec_int(&p, &a)) {
            vm->raise_error(0xe);
            return;
        }
    }
    {
        ScriptValue v = vm->pop_inline();
        if (!script_value_decode(&v, &id, &fx, &ff)) {
            vm->throw_error(0xe);
            return;
        }
    }
    {
        ScriptValue q = vm->pop_inline();
        if (!vmc_dec_int(&q, &c)) {
            vm->raise_error(0xe);
            return;
        }
    }
    int r;
    if (c == -13)
        r = ((B42f430 *)g_5adc50)->autocalc_set_unit_fate(0, id, a);
    else if (c == -14)
        r = ((B42f430 *)g_5adc50)->autocalc_set_unit_fate(1, id, a);
    else {
        vm->set_error_message(g_555f08);
        return;
    }
    if (r == 0)
        vm->set_error_message(g_555f20);
}
