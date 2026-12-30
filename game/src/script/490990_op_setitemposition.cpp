#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2d.h"
void __cdecl op_setitemposition(GameScript *vm)
{
    int a, b, c, fx;
    float ff;
    char *u;
    {
        ScriptValue p = vm->pop_inline();
        if (!vmc_dec_int(&p, &a)) {
            vm->raise_error(0xe);
            return;
        }
    }
    {
        ScriptValue v = vm->pop_inline();
        if (!script_value_decode(&v, &b, &fx, &ff)) {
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
    if (f4906d0(vm, &u)) {
        int *o = ((B48d810 *)u)->dialog_item_at(c);
        if (o == 0) {
            vm->set_error_message(g_55c468);
            return;
        }
        lom_cst(8, &(o[0]),  (b));
        o[(2)] = a;
    }
}
