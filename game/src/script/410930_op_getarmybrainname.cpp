#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2a.h"
#include "../../include/lom/lp64.h"
void __cdecl op_getarmybrainname(GameScript *vm)
{LOM_UNSHIFTED("src/vm/410930_op_getarmybrainname.cpp: view unknown step: V:__Z19op_getarmybrainnameP10GameScript:p:55137@src/vm/410930_op_getarmybrainname.cpp + 0x0 as T:ScriptValue#4b0136d3");
    EngUnit *u;
    if (fetch_unit(vm, &u)) {
        int t;
        char *p = ((W2U *)u)->army_find_champion_with_brain(&t);
        if (p == 0) {
            vm->set_error_message(g_5557b8);
            VM_PUSH_LOCALVAL(vm, 1, 0);
        } else {
            ScriptValue v = *(ScriptValue *)(p + LOM_SZ(0x14, 0x18));
            int n = vm->sp;
            if (n != 0) {
                n--;
                vm->sp = n;
                vm->stack[n] = v;
            } else {
                vm->throw_error(3);
            }
        }
    }
}
