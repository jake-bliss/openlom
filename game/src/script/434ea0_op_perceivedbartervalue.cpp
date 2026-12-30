#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2d_p3.h"
void __cdecl op_perceivedbartervalue(GameScript *vm)
{
    int a, id;
    {
        ScriptValue v = vm->pop_inline();
        if (!vmc_dec_int(&v, &a)) {
            vm->raise_error(0xe);
            return;
        }
    }
    {
        int i1;
        float f1;
        ScriptValue v = vm->pop_inline();
        if (!script_value_decode(&v, &id, &i1, &f1)) {
            vm->throw_error(0xe);
            return;
        }
    }
    int r = ((B434920 *)g_584cd4)->barter_side_perceived_value(id, a);
    VM_PUSH_LOCALVAL(vm, 1, r);
}
