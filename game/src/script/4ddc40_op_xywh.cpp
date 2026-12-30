#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2d_p3.h"
void __cdecl op_xywh(GameScript *vm)
{
    int a, b, c, d;
    {
        int i;
        float f;
        ScriptValue v = ((W2c1VM *)vm)->pop_raise_inline();
        if (!script_value_decode(&v, &a, &i, &f)) {
            vm->throw_error(0xe);
            return;
        }
    }
    {
        int i;
        float f;
        ScriptValue v = ((W2c1VM *)vm)->pop_raise_inline();
        if (!script_value_decode(&v, &b, &i, &f)) {
            vm->throw_error(0xe);
            return;
        }
    }
    {
        int i;
        float f;
        ScriptValue v = ((W2c1VM *)vm)->pop_raise_inline();
        if (!script_value_decode(&v, &c, &i, &f)) {
            vm->throw_error(0xe);
            return;
        }
    }
    {
        int i;
        float f;
        ScriptValue v = ((W2c1VM *)vm)->pop_raise_inline();
        if (!script_value_decode(&v, &d, &i, &f)) {
            vm->raise_error(0xe);
            return;
        }
    }
    int r = ((B493390 *)imp_table)->graphic_new_xywh(d, c, b, a);
    VM_PUSH_LOCALVAL(vm, 1, r);
}
