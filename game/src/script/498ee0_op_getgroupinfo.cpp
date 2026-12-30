#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2c.h"
void __cdecl op_getgroupinfo(GameScript *vm)
{
    ScriptValue v = ((W2c3VM *)vm)->pop_raise_inline();
    int id, fx, x, y;
    float ff;
    char c1, c2;
    if (!script_value_decode(&v, &id, &fx, &ff)) {
        vm->error_code = 0xe;
        goto report;
    }
    {
        char *o = ((B482ac0 *)g_5aa12c)->f482ac0(id, 0);
        if (o == 0) {
            vm->set_error_message(msg_no_army);
            return;
        }
        ((B498e70 *)o)->army_get_group_info(&x, &y, &c1, &c2);
        VM_PUSH_LOCALVAL(vm, 1, x);
        VM_PUSH_LOCALVAL(vm, 1, y);
        return;
    }
report:
    vm->report();
    vm->error_code = 0;
    vm->error_aux = 0;
}
