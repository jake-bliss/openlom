#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap16146.h"

#include "../../include/lom/game/script/ops_c.h"
void __cdecl op_getartifactspurchased(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    int k;
    if (!vmc_dec_int(&v, &k)) {
        vm->raise_error(0xe);
        return;
    }
    if (k > 0x63) {
        VM_PUSH_LOCALVAL(vm, 1, -1);
    } else {
        ScriptValue r;
        r.tag = 1;
        r.i = g_586cec[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5795052 + lom_ix(k) * 4) - 5828564) / 4)];
        vm_push_valarg(vm, r);
    }
}
