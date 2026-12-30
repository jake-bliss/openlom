#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w3a3.h"
void __cdecl op_setmaxlightningbolts(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    int a;
    if (!vmc_dec_int(&v, &a)) {
        vm->throw_error(0xe);
        return;
    }
    ((B4a2c40 *)g_584ca8)->lightning_alloc_bolts(a);
}
