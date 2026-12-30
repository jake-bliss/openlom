#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/machine.h"
#include "../../include/lom/game/script/ops_d.h"
void __cdecl op_createnetworkgame(GameScript *vm)
{
    int r = 0;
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
    if (s) {
        if (network_session)
            r = network_session->create_game(s);
        else
            r = 0;
    }
    ScriptValue o;
    o.tag = 1;
    o.i = r ? -1 : 0;
    vm_push_valarg(vm, o);
}
