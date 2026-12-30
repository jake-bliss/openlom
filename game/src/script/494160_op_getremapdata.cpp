#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2c.h"
void __cdecl op_getremapdata(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    int id;
    if (!vmc_dec_int(&v, &id)) {
        vm->raise_error(0xe);
        return;
    }
    int *r = ((B4928e0 *)imp_table)->graphic_get_remap(id);
    if (r == 0) {
        vm->set_error_message(g_55c598);
        return;
    }
    VM_PUSH_LOCALVAL(vm, 1, r[1]);
    VM_PUSH_LOCALVAL(vm, 1, r[0]);
}
