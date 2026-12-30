#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2b.h"
void __cdecl op_championhasbrain(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    int id;
    if (!vmc_dec_int_tp(v.tag, v.i, &id)) {
        vm->throw_error(0xe);
        return;
    }
    int r = ((B40f4e0 *)g_5aeed0)->champion_brain_list_find(id) ? -1 : 0;
    VM_PUSH_LOCALVAL(vm, 1, r);
}
