#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap16146.h"

#include "../../include/lom/game/script/ops_c.h"
void __cdecl op_getvirtualspellid(GameScript *vm)
{
    ScriptValue a = vm->pop_inline();
    int x;
    if (!vmc_dec_int(&a, &x)) {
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
    ScriptValue r;
    r.tag = 1;
    r.i = g_586f44[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5795652 + lom_ix(off * 240 + x) * 4) - 5829164) / 4)];
    vm_push_valarg(vm, r);
}
