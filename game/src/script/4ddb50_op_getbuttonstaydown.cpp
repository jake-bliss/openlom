#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2c.h"
void __cdecl op_getbuttonstaydown(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    int x;
    if (!vmc_dec_int(&v, &x)) {
        vm->throw_error(0xe);
        return;
    }
    char *o = (char *)((B493330 *)imp_table)->graphic_get_button(x);
    if (o == 0) {
        vm->set_error_message(msg_no_button);
        return;
    }
    VM_PUSH_LOCALVAL(vm, 1, (*(int *)(o + ( 24 )) & 4) ? -1 : 0);
}
