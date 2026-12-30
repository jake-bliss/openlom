#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2b.h"
void __cdecl op_requestleader(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    int id;
    if (!vmc_dec_int(&v, &id))
        vm->raise_error(0xe);
    int r = ((B4b6af0 *)g_5cd358)->net_request_leader(id);
    VM_PUSH_LOCALVAL(vm, 1, r);
}
