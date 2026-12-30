#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4b2.h"
void __cdecl op_setimpplayerimp(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    int a, id;
    if (!vmc_dec_int_v(v, &a)) {
        vm->throw_error(0xe);
        return;
    }
    v = vm->pop_inline();
    if (!vmc_dec_int_v(v, &id)) {
        vm->throw_error(0xe);
        return;
    }
    W4b2Imp *p = ((W4b2_492880 *)imp_table)->graphic_get_imp_player(id);
    if (p == 0) {
        vm->set_error_message(msg_impplayer_not_found);
        return;
    }
    ((W4b2ImpX *)p)->imp_player_set_imp(((B492850 *)imp_table)->graphic_get_imp(a));
}
