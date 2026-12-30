#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4a_p1.h"
#include "../../include/lom/lp64.h"
void __cdecl op_enumspelleffects(GameScript *vm)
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
    int e = vm->error_code;
    vm->error_code = 0;
    vm->error_aux = 0;
    if (e == 0) {
        for (Entity *o = ((W4a1B4fbe60 *)map_entity_table)->f4fbe60(0, 4); o != 0;
             o = ((W4a1B4fbe60 *)map_entity_table)->f4fbe60(o, 4)) {
            int id = *(int *)((char *)o + (80));
            VM_PUSH_LOCALVAL(vm, 1, id);
            vm->exec_value(v.tag, LOM_SVV(v));
            int x = vm->exit_flag;
            vm->exit_flag = vm->quit_flag;
            if (x != 0)
                return;
        }
    }
}
