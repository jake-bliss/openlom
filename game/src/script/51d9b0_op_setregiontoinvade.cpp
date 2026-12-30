#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4a_p3.h"
void __cdecl op_setregiontoinvade(GameScript *vm)
{
    W4a3B51d560 *o = (W4a3B51d560 *)w4a3_f51d8e0();
    if (o == 0) {
        vm->set_error_message(msg_no_ai);
        return;
    }
    int id;
    ScriptValue v = vm->pop_inline();
    if (!vmc_dec_int(&v, &id)) {
        vm->throw_error(0xe);
        return;
    }
    o->f51d570(id);
}
