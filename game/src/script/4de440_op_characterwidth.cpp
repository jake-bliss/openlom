#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2d_p3.h"
void __cdecl op_characterwidth(GameScript *vm)
{
    int b, a, c;
    {
        ScriptValue v = vm->pop_inline();
        if (!vmc_dec_int(&v, &b)) {
            vm->raise_error(0xe);
            return;
        }
    }
    {
        int i2;
        float f2;
        ScriptValue v = vm->pop_inline();
        if (!script_value_decode(&v, &c, &i2, &f2)) {
            vm->throw_error(0xe);
            return;
        }
    }
    {
        ScriptValue v = vm->pop_inline();
        if (!vmc_dec_int(&v, &a)) {
            vm->raise_error(0xe);
            return;
        }
    }
    if (!((B493300 *)imp_table)->f493300(a, c, b))
        vm->set_error_message(g_5728bc);
}
