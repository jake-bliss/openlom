#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap16146.h"

#include "../../include/lom/game/script/ops_f.h"
void __cdecl op_selectionbitgetunit(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    int x;
    if (!vmc_dec_int(&v, &x)) {
        vm->throw_error(0xe);
        return;
    }
    ScriptValue r;
    r.tag = 1;
    r.i = g_584610[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5785104 + lom_ix(x) * 4) - 5817656) / 4)];
    vm_push_valarg(vm, r);
}
