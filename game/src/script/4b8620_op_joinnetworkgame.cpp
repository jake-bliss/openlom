#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/machine.h"
#include "../../include/lom/game/script/ops_d.h"
void __cdecl op_joinnetworkgame(GameScript *vm)
{
    int r = 0;
    ScriptValue v = vm->pop_inline();
    int x;
    if (!vmc_dec_int(&v, &x)) {
        vm->raise_error(0xe);
        goto push;
    }
    if (network_session)
        r = network_session->join_game(x);
    else
        r = 0;
    if (r == 0)
        vm->set_error_message(g_55d454);
push:
    ScriptValue o;
    o.tag = 1;
    o.i = r ? -1 : 0;
    vm_push_valarg(vm, o);
}
