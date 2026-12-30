#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4b3.h"
void __cdecl op_getscenarioproperty(GameScript *vm)
{
    int id, val;
    ScriptValue a = vm->pop_inline();
    if (!vmc_dec_int_v(a, &id)) {
        vm->raise_error(0xe);
        return;
    }
    if (!W4B3_SCEN->scenario_flags_get(id, &val)) {
        val = 0;
        vm->set_error_message(g_55dac4);
    }
    if (W4B3_SCEN->f4c9090(id)) {
        ScriptValue o; o.tag = 1; o.i = val ? -1 : 0; vm_push_valarg(vm, o);
    } else {
        VM_PUSH_LOCALVAL(vm, 1, val);
    }
}
