#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_h_b.h"
void __cdecl op_anythinglocation(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    int id;
    if (!vmc_dec_int(&v, &id)) {
        vm->raise_error(0xe);
        return;
    }
    Entity *e = g_state.map.table.get(id);
    if (e == 0) {
        vm->set_error_message(msg_no_sprite);
        VM_PUSH_VALUE(vm, 1, -1);
        return;
    }
    VM_PUSH_VALUE(vm, 1, e->location);
}
