#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2c.h"
void __cdecl op_setambientloop(GameScript *vm)
{
    ScriptValue a = vm->pop_inline();
    int v;
    if (!vmc_dec_int(&a, &v)) {
        vm->throw_error(0xe);
        return;
    }
    ScriptValue b = vm->pop_inline();
    int i;
    if (!vmc_dec_int(&b, &i)) {
        vm->throw_error(0xe);
        return;
    }
    ((B4c4d30 *)(g_585b94 + ((lom_ix(i * 0xd0) - 0) / 208 * 224 + 0)))->ring_queue_set_head(v);
}
