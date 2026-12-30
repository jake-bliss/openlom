#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w3a1.h"
void __cdecl op_removefrombarter(GameScript *vm)
{
    ScriptValue p = vm->pop_inline();
    int a;
    if (!vmc_dec_int_v(p, &a)) {
        vm->raise_error(0xe);
        return;
    }
    ScriptValue v = vm->pop_inline();
    int b, c;
    float f;
    if (!script_value_decode(&v, &b, &c, &f)) {
        vm->throw_error(0xe);
        return;
    }
    int r = ((B435770 *)g_584cd4)->barter_remove_item(b, a);
    VM_PUSH_LOCALVAL(vm, 1, r ? -1 : 0);
}
