#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_h_d.h"
void __cdecl op_partialarmystrength(GameScript *vm)
{
    int a, b, f;
    float g;
    {
        ScriptValue v = vm->pop_inline();
        if (!vmc_dec_int(&v, &a)) {
            vm->raise_error(0xe);
            return;
        }
    }
    {
        ScriptValue v = vm->pop_inline();
        if (!script_value_decode(&v, &b, &f, &g)) {
            vm->throw_error(0xe);
            return;
        }
    }
    OhdArmy *army = (OhdArmy *)g_state.lookup_army(b, 0x2f);
    if (!army) {
        vm->set_error_message(msg_army_not_found);
        return;
    }
    int r = army->f421880(a);
    VM_PUSH_LOCALVAL(vm, 1, r);
}
