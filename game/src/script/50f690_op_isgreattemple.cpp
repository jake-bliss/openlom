#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_h_d.h"
void __cdecl op_isgreattemple(GameScript *vm)
{LOM_UNSHIFTED("src/vm/50f690_op_isgreattemple.cpp: view parted flow: V:__Z16op_isgreattempleP10GameScript:t:53686@src/vm/50f690_op_isgreattemple.cpp + 0x0 as T:T50f790@src/eng/50f790_tsprite_is_great_temple.cpp");
    int x, f;
    float g;
    ScriptValue v = ((OhVMd *)vm)->pop_raise_inline();
    if (!script_value_decode(&v, &x, &f, &g)) {
        vm->throw_error(0xe);
        return;
    }
    S12Tsp *t = (S12Tsp *)g_state.find(x, 1);
    if (!t) {
        VM_PUSH_LOCALVAL(vm, 1, 0);
        return;
    }
    int r = t->f50f790();
    VM_PUSH_LOCALVAL(vm, 1, r ? -1 : 0);
}
