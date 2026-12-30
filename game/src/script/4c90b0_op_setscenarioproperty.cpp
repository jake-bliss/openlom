#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2c.h"
extern char g_55dab8[];
void __cdecl op_setscenarioproperty(GameScript *vm)
{
    ScriptValue a = vm->pop_inline();
    int x;
    if (!vmc_dec_int_tp(a.tag, a.i, &x))
        goto bad;
    {
        ScriptValue b = vm->pop_inline();
        int y;
        if (!vmc_dec_int_tp(b.tag, b.i, &y))
            goto bad;
        if (((B4c8fe0 *)(g_5aa12c + (30760)))->scenario_flags_set(y, x) == 0)
            vm->set_error_message((const char *)&g_55dab8);
        return;
    }
bad:
    vm->throw_error(0xe);
}
