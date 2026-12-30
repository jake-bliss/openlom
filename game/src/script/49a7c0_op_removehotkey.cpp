#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2c.h"
void __cdecl op_removehotkey(GameScript *vm)
{
    ScriptValue a = vm->pop_inline();
    int k;
    if (!vmc_dec_int_tp(a.tag, a.i, &k))
        goto bad;
    {
        ScriptValue b = vm->pop_inline();
        int f;
        if (!vmc_dec_int_tp(b.tag, b.i, &f))
            goto bad;
        if (f == 0)
            k += 1000;
        ((B49a3e0 *)hotkey_table)->hotkey_table_remove(k);
        return;
    }
bad:
    vm->throw_error(0xe);
}
