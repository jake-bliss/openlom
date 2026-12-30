#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_h.h"
void __cdecl op_getspritelocation(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    int x;
    if (!vmc_dec_int(&v, &x)) {
        vm->throw_error(0xe);
        return;
    }
    Entity *e = g_state.map.table.get(x);
    if (e == 0) {
        vm->set_error_message(msg_no_sprite);
        return;
    }
    VM_PUSH_LOCALVAL(vm, 1, PF(e, int, 56));
}
