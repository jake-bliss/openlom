#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/machine.h"
#include "../../include/lom/game/script/ops_d.h"
void __cdecl op_setproviderbuttontexture(GameScript *vm)
{
    int val;
    {
        ScriptValue v = vm->pop_inline();
        if (!vmc_dec_int(&v, &val)) {
            vm->raise_error(0xe);
            return;
        }
    }
    int idx;
    {
        ScriptValue w = vm->pop_inline();
        int b;
        float c;
        if (!script_value_decode(&w, &idx, &b, &c)) {
            vm->throw_error(0xe);
            return;
        }
    }
    if (idx >= 0 && idx < 8) {
        if (network_session)
            network_session->set_provider_tex(idx, val);
    } else {
        vm->set_error_message(g_557f6c);
    }
}
