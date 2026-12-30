#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2c.h"
void __cdecl op_getdoodadheight(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    int a;
    if (!vmc_dec_int(&v, &a)) {
        vm->raise_error(0xe);
        return;
    }
    long o = (long)((B492760 *)imp_table)->graphic_get_doodad(a);
    if (o == 0) {
        vm->set_error_message(msg_no_doodad);
        VM_PUSH_LOCALVAL(vm, 1, 0);
    } else {
        VM_PUSH_LOCALVAL(vm, 1, *(int *)(o + ( 20 )));
    }
}
