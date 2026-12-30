#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2c.h"
#include "../../include/lom/lp64.h"
extern char g_57278c[];
void __cdecl op_getimpfilename(GameScript *vm)
{
    ScriptValue v = ((W2c3VM *)vm)->pop_raise_inline();
    int id, fx;
    float ff;
    if (!script_value_decode(&v, &id, &fx, &ff)) {
        vm->error_code = 0xe;
        goto report;
    }
    {
        char *o = ((B492850 *)imp_table)->graphic_get_imp(id);
        if (o == 0) {
            vm->set_error_message(g_57278c);
            VM_PUSH_LOCALVAL(vm, 1, 0);
            return;
        }
        char *name = o + (24);
        if (name != 0) {
            VM_PUSH_LOCALVAL(vm, 8, LOM_SVP(name));
            return;
        }
        VM_PUSH_LOCALVAL(vm, 1, 0);
        return;
    }
report:
    vm->report();
    vm->error_code = 0;
    vm->error_aux = 0;
}
