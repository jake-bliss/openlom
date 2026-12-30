#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2c.h"
void __cdecl op_seteditscrolldelay(GameScript *vm)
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
    char *o = ((B493360 *)imp_table)->graphic_get_edit_box(b);
    if (o != 0)
        *(int *)(o + (44)) = a;
}
