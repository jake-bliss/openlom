#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap16146.h"

#include "../../include/lom/game/script/ops_c.h"
void __cdecl op_setartifactspurchased(GameScript *vm)
{
    ScriptValue a = vm->pop_inline();
    int val;
    if (!vmc_dec_int(&a, &val)) {
        vm->throw_error(0xe);
        return;
    }
    ScriptValue b = vm->pop_inline();
    int idx;
    if (!vmc_dec_int(&b, &idx)) {
        vm->throw_error(0xe);
        return;
    }
    g_586cec[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5795052 + lom_ix(idx) * 4) - 5828564) / 4)] = val;
}
