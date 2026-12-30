#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2d_p3.h"
void __cdecl op_getfatecount(GameScript *vm)
{
    int a, b, out;
    {
        int i1;
        float f1;
        ScriptValue v = ((W2c1VM *)vm)->pop_raise_inline();
        if (!script_value_decode(&v, &a, &i1, &f1)) {
            vm->throw_error(0xe);
            return;
        }
    }
    {
        int i2;
        float f2;
        ScriptValue v = ((W2c1VM *)vm)->pop_raise_inline();
        if (!script_value_decode(&v, &b, &i2, &f2)) {
            vm->throw_error(0xe);
            return;
        }
    }
    int r;
    if (b == -13) {
        r = ((B42f3c0 *)g_5adc50)->autocalc_count_units_with_fate(0, a, &out);
    } else if (b == -14) {
        r = ((B42f3c0 *)g_5adc50)->autocalc_count_units_with_fate(1, a, &out);
    } else {
        vm->set_error_message(g_555f08);
        VM_PUSH_LOCALVAL(vm, 1, -1);
        return;
    }
    if (r < 0)
        vm->set_error_message(g_555f20);
    VM_PUSH_LOCALVAL(vm, 1, r);
}
