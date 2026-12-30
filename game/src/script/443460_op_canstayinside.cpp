#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_g.h"
#include "../../include/lom/direct.h"
#include "../../include/lom/nfield.h"
void __cdecl canstayinside_q(GameScript *vm)
{LOM_UNSHIFTED("src/vm/443460_op_canstayinside.cpp: view parted flow: V:__Z15canstayinside_qP10GameScript:c:61472@src/vm/443460_op_canstayinside.cpp + 0x0 as T:B13@src/eng/43e910_building_enum_possible.cpp");
    int r = 0;
    ScriptValue a = ((OgVM *)vm)->pop_raise_inline();
    int x, fx;
    float ff;
    if (!script_value_decode(&a, &x, &fx, &ff)) {
        vm->throw_error(0xe);
        return;
    }
    Entity *c = g_state.find(x, 2);
    Entity *d = g_state.find(x, 3);
    if (c != 0)
        d = ((OgM *)c)->f43e7b0();
    if (d != 0) {
        if ((*(int *)((char *)(void *)((lom_iptr)(d) | 0) + (304))) > 0)
            r = 1;
    } else {
        OutputDebugStringA(g_556724);
    }
    VM_PUSH_LOCALVAL(vm, 1, r ? -1 : 0);
}
