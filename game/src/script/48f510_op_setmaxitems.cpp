#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4b2.h"
void __cdecl op_setmaxitems(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    int n, id;
    if (!vmc_dec_int_v(v, &n)) {
        vm->throw_error(0xe);
        return;
    }
    v = vm->pop_inline();
    if (!vmc_dec_int_v(v, &id)) {
        vm->throw_error(0xe);
        return;
    }
    unsigned *d = ((B5005f0 *)&g_584ae8)->f5005f0(id);
    if (d == 0) {
        vm->set_error_message(g_55c384);
        return;
    }
    if (!((W4b2_48d5b0 *)d)->dialog_allocate_items(n))
        vm->set_error_message(g_55c370);
}
