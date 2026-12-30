#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2d.h"
void __cdecl op_getregionatscreenxy(GameScript *vm)
{
    int x;
    {
        ScriptValue v = vm->pop_inline();
        if (!vmc_dec_int(&v, &x)) {
            vm->raise_error(0xe);
            return;
        }
    }
    ScriptValue w = vm->pop_inline();
    int a, fx;
    float ff;
    if (!script_value_decode(&w, &a, &fx, &ff)) {
        vm->throw_error(0xe);
        return;
    }
    int r = ((B4c5ca0 *)&region_map)->f4c5ca0(a, x);
    VM_PUSH_LOCALVAL(vm, 1, r);
}
