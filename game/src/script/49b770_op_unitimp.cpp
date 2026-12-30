#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4b2.h"
void __cdecl op_unitimp(GameScript *vm)
{
    ScriptValue a = vm->pop_inline();
    char *s;
    int err = vm->error_code;
    vm->error_code = 0;
    vm->error_aux = 0;
    if (err != 0) {
        s = 0;
    } else if ((char)a.tag != 8) {
        vm->throw_error(0xe);
        s = 0;
    } else {
        s = a.s;
    }
    W4b2List l;
    l.f49dd20(imp_action_names);
    if (s != 0) {
        int r = ((W4b2_4923e0 *)imp_table)->graphic_new_imp(s, &l);
        char *o = ((B492850 *)imp_table)->graphic_get_imp(r);
        if (o != 0)
            ((W4b2_49ab90 *)o)->f49ab90(1);
        VM_PUSH_LOCALVAL(vm, 1, r);
    }
}
