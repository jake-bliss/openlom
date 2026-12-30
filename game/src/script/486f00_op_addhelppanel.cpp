#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w3a2.h"
void __cdecl op_addhelppanel(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    int x;
    if (!vmc_dec_int(&v, &x)) {
        vm->throw_error(0xe);
        return;
    }
    ((B486c50 *)&g_5aa1f0)->help_panels_add(x);
}
