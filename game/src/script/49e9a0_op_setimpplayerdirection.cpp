#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4b2.h"
void __cdecl op_setimpplayerdirection(GameScript *vm)
{
    int a, b, id;
    {
        ScriptValue t = vm->pop_inline();
        if (!vmc_dec_int_v(t, &a)) {
            vm->raise_error(0xe);
            return;
        }
    }
    {
        ScriptValue v = vm->pop_inline();
        int fx;
        float ff;
        if (!script_value_decode(&v, &b, &fx, &ff)) {
            vm->throw_error(0xe);
            return;
        }
    }
    {
        ScriptValue t = vm->pop_inline();
        if (!vmc_dec_int_v(t, &id)) {
            vm->raise_error(0xe);
            return;
        }
    }
    W4b2Imp *p = ((W4b2_492880 *)imp_table)->graphic_get_imp_player(id);
    if (p == 0) {
        vm->set_error_message(msg_impplayer_not_found);
        return;
    }
    ((W4b2ImpX *)p)->f49dc60(b, a);
}
