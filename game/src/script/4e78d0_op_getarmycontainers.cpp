#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w3a4.h"
void __cdecl op_getarmycontainers(GameScript *vm)
{
    int id, fx;
    float ff;
    ScriptValue v = ((W3a4VM *)vm)->pop_raise_inline();
    if (!script_value_decode(&v, &id, &fx, &ff)) {
        vm->error_code = 0xe;
        goto rep;
    }
    {
        char *o = ((B482ac0 *)g_5aa12c)->f482ac0(id, 0);
        if (o == 0) { o = (char *)((B485080 *)g_5aa12c)->f485080(id, 0x3f); if (o == 0) { VM_PUSH_LOCALVAL(vm, 1, 0); } else { int r = ((B4e7170 *)o)->army_layout_selection_groups(); VM_PUSH_LOCALVAL(vm, 1, r); } } else { int r = ((B4e7170 *)o)->army_layout_selection_groups(); VM_PUSH_LOCALVAL(vm, 1, r); }
        return;
    }
full:
    vm->error_code = 3;
rep:
    vm->report();
    vm->error_code = 0;
    vm->error_aux = 0;
}
