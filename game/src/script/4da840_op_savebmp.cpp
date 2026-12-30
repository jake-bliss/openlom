#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4b3.h"
void __cdecl op_savebmp(GameScript *vm)
{
    int id, fx;
    float f;
    char *s = w4b3_pop_str_r(vm);
    if (s == 0)
        return;
    ScriptValue b = vm_pop_raise(vm);
    if (script_value_decode(&b, &id, &fx, &f)) {
        W4b3Page *p = W4B3_PAGES->graphic_get_page(id);
        if (p == 0) {
            vm->set_error_message(g_5726cc);
            VM_PUSH_LOCALVAL(vm, 1, 0);
        }
        ScriptValue o;
        o.tag = 1;
        o.i = p->f43b500(s) ? -1 : 0;
        vm_push_valarg(vm, o);
    } else {
        vm->throw_error(0xe);
    }
}
