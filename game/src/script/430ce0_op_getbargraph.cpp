#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2c.h"
void __cdecl op_getbargraph(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    int id;
    if (!vmc_dec_int(&v, &id)) {
        vm->throw_error(0xe);
        return;
    }
    int *p = ((B4927c0 *)imp_table)->graphic_get_bargraph(id);
    if (p == 0) {
        vm->set_error_message(g_555fa0);
        return;
    }
    VM_PUSH_LOCALVAL(vm, 1, p[( 8 )]);
}
