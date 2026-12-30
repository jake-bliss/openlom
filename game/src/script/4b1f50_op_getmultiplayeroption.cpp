#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2c.h"
void __cdecl op_getmultiplayeroption(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    int id;
    if (!vmc_dec_int_tp(v.tag, v.i, &id)) {
        vm->raise_error(0xe);
        return;
    }
    signed char a = *((B4b1db0 *)net_multiplayer_options)->net_option_at(id);
    signed char b = ((B4b1db0 *)net_multiplayer_options)->net_option_at(id)[4];
    ScriptValue r; r.tag = 1; r.i = (int)b * (int)a; vm_push_valarg(vm, r);
}
