#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/machine.h"
#include "../../include/lom/game/script/ops_d.h"
void __cdecl op_getproviderbuttontexture(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    int idx;
    if (!vmc_dec_int(&v, &idx)) {
        vm->raise_error(0xe);
        return;
    }
    if (idx >= 0 && idx < 8) {
        int r;
        if (network_session)
            r = network_session->get_provider_tex(idx);
        else
            r = -1;
        VM_PUSH_LOCALVAL(vm, 1, r);
    } else {
        vm->set_error_message(g_557f6c);
    }
}
