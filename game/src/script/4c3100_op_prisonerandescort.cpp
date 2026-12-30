#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2d.h"
void __cdecl op_prisonerandescort(GameScript *vm)
{
    int x, a, fx;
    float ff;
    {
        ScriptValue v = vm->pop_inline();
        if (!vmc_dec_int(&v, &x)) {
            vm->raise_error(0xe);
            return;
        }
    }
    {
        ScriptValue w = vm->pop_inline();
        if (!script_value_decode(&w, &a, &fx, &ff)) {
            vm->throw_error(0xe);
            return;
        }
    }
    if (a == x) {
        vm->set_error_message(g_55d92c);
        return;
    }
    char *o1 = ((B482ac0 *)g_5aa12c)->f482ac0(a, 0);
    char *o2 = (char *)((B485080 *)g_5aa12c)->f485080(x, 0x2f);
    if (o1 != 0 && o2 != 0)
        ((B4c1b40 *)g_5aa12c)->army_send_prisoner_and_escort(a, x);
}
