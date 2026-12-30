#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2c.h"
void __cdecl op_addambientsound(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    int a, b;
    if (!vmc_dec_int(&v, &a))
        goto err;
    v = vm->pop_inline();
    if (!vmc_dec_int(&v, &b)) {
err:
        vm->throw_error(0xe);
        return;
    }
    ((B47ac30 *)(g_585b94 + ((lom_ix(b * 0xd0) - 0) / 208 * 224 + 0)))->ambient_list_add(a);
}
