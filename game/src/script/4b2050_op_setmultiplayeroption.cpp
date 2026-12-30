#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2c.h"
void __cdecl op_setmultiplayeroption(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    int a, b;
    if (!vmc_dec_int(&v, &a))
        goto err;
    v = vm->pop_inline();
    if (!vmc_dec_int(&v, &b)) {
err:
        vm->throw_error(0xe);
        return;
    }
    ((B4b1c20 *)net_multiplayer_options)->net_option_set_value((char)b, (char)a, 1);
}
