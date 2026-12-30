#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap16146.h"

#include "../../include/lom/game/script/ops_c.h"
void __cdecl op_setvirtualspellid(GameScript *vm)
{
    ScriptValue a = vm->pop_inline();
    int val;
    if (!vmc_dec_int(&a, &val)) {
        vm->raise_error(0xe);
        return;
    }
    ScriptValue b = vm->pop_inline();
    int off, fx;
    float ff;
    if (!script_value_decode(&b, &off, &fx, &ff)) {
        vm->throw_error(0xe);
        return;
    }
    ScriptValue c = vm->pop_inline();
    int x;
    if (!vmc_dec_int(&c, &x)) {
        vm->raise_error(0xe);
        return;
    }
    if ((unsigned)(x * 240 + off) < 2 * 240)
        g_586f44[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5795652 + lom_ix(x * 240 + off) * 4) - 5829164) / 4)] = val;
}
