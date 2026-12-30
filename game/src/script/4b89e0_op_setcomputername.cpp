#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2b.h"
void __cdecl op_setcomputername(GameScript *vm)
{
    ScriptValue a = vm->pop_inline();
    char *s;
    int err = vm->error_code;
    vm->error_code = 0;
    vm->error_aux = 0;
    if (err != 0) {
        s = 0;
    } else if ((char)a.tag != 8) {
        vm->throw_error(0xe);
        s = 0;
    } else {
        s = a.s;
    }
    if (s != 0) {
        int ok;
        if (network_session != 0)
            ok = ((B4b80a0 *)network_session)->net_set_local_computer_name(s, 0);
        else
            ok = 1;
        if (!ok)
            vm->set_error_message(g_55d4a0);
    }
}
