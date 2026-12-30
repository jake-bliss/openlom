#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w3a2.h"
void __cdecl op_geteditdata(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    int x;
    if (!vmc_dec_int(&v, &x)) {
        vm->throw_error(0xe);
        return;
    }
    int r = ((B47b7b0 *)g_5aa08c)->edit_input_get_data(x);
    VM_PUSH_LOCALVAL(vm, 1, r);
}
