#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2b.h"
void __cdecl op_decmultiplayeroption(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    int id;
    if (!vmc_dec_int_tp(v.tag, v.i, &id)) {
        vm->throw_error(0xe);
        return;
    }
    signed char *p = ((B4b1db0 *)net_multiplayer_options)->net_option_at(id);
    p[0] -= p[3];
    p[0] = p[0] < p[2] ? p[0] : p[2];
    p[0] = p[0] > p[1] ? p[0] : p[1];
}
