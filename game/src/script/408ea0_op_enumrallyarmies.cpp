#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4a_p2.h"
#include "../../include/lom/lp64.h"
void __cdecl op_enumrallyarmies(GameScript *vm)
{
    ScriptValue a = vm->pop_inline();
    int hi = map_entity_high_index;
    int i;
    for (i = g_5ae998; i <= hi; i++) {
        W4a2E *e = ((W4a2B4f6000 *)map_entity_table)->f4f6000(i);
        if (e != 0 && e->f4 == 0 && ((W4a2B407ba0 *)e)->f407ba0() != 0) {
            int r = e->f28;
            VM_PUSH_LOCALVAL(vm, 1, r);
            vm->exec_value(a.tag, LOM_SVV(a));
            int t = vm->exit_flag;
            vm->exit_flag = vm->quit_flag;
            if (t != 0)
                return;
        }
    }
}
