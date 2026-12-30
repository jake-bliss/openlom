#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_h_d.h"
void __cdecl op_isconquered(GameScript *vm)
{
    int x, f;
    float g;
    ScriptValue v = ((OhVMd *)vm)->pop_raise_inline();
    if (!script_value_decode(&v, &x, &f, &g)) {
        vm->throw_error(0xe);
        return;
    }
    S12Tsp *t = (S12Tsp *)g_state.find(x, 1);
    if (!t) {
        vm->set_error_message(msg_no_terrain_sprite);
        VM_PUSH_LOCALVAL(vm, 1, 0);
        return;
    }
    int r = t->f50c7f0();
    VM_PUSH_LOCALVAL(vm, 1, r ? -1 : 0);
}
