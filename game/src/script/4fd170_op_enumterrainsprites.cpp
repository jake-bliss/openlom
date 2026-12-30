#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4a_p2.h"
#include "../../include/lom/lp64.h"
void __cdecl op_enumterrainsprites(GameScript *vm)
{
    ScriptValue v = ((W2d1VM *)vm)->pop_raise_inline();
    if (vmc_41da00(vm) == 0) {
        if ((char)v.tag != 6 || (v.tag & 0x100)) {
            vm->raise_error(0x12);
            v.tag = 0;
        }
    } else {
        v.tag = 0;
    }
    if (W2d1ClrErr(vm) == 0) {
        W4a2E *e = ((W4a2B4fbe60 *)map_entity_table)->f4fbe60(0, 1);
        while (e != 0) {
            W4a2E *n = ((W4a2B4fbe60 *)map_entity_table)->f4fbe60(e, 1);
            int r = e->f28;
            VM_PUSH_LOCALVAL(vm, 1, r);
            vm->exec_value(v.tag, LOM_SVV(v));
            int t = vm->exit_flag;
            vm->exit_flag = vm->quit_flag;
            if (t != 0)
                break;
            e = n;
        }
    }
}
