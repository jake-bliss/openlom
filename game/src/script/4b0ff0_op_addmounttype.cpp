#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4b2.h"
void __cdecl op_addmounttype(GameScript *vm)
{
    W4b2Mount m;
    m.mount_type_ctor();
    m.c = vm->pop_inline();
    m.b = vm->pop_inline();
    m.a = vm->pop_inline();
    int err = vm->error_code;
    vm->error_code = 0;
    vm->error_aux = 0;
    if (err != 0)
        return;
    int r = ((W4b2_50d140 *)g_5cd328)->f50d140(&m);
    VM_PUSH_LOCALVAL(vm, 1, r);
    if (r < 0)
        vm->set_error_message(g_55cd9c);
}
