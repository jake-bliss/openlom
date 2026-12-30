#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2b.h"
void __cdecl op_getbarterarmy(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    int id;
    if (!vmc_dec_int_tp(v.tag, v.i, &id)) {
        vm->raise_error(0xe);
        return;
    }
    int r = ((B4339d0 *)g_584cd4)->f4339d0(id, g_5a7d90[local_player_record_index].f0);
    VM_PUSH_LOCALVAL(vm, 1, r);
}
