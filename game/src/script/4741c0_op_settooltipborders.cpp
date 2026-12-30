#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2d_p3.h"
void __cdecl op_settooltipborders(GameScript *vm)
{
    int rc[4];
    {
        int i;
        float f;
        ScriptValue v = ((W2c1VM *)vm)->pop_raise_inline();
        if (!script_value_decode(&v, &rc[2], &i, &f)) {
            vm->throw_error(0xe);
            return;
        }
    }
    {
        int i;
        float f;
        ScriptValue v = ((W2c1VM *)vm)->pop_raise_inline();
        if (!script_value_decode(&v, &rc[3], &i, &f)) {
            vm->throw_error(0xe);
            return;
        }
    }
    {
        int i;
        float f;
        ScriptValue v = ((W2c1VM *)vm)->pop_raise_inline();
        if (!script_value_decode(&v, &rc[0], &i, &f)) {
            vm->throw_error(0xe);
            return;
        }
    }
    {
        int i;
        float f;
        ScriptValue v = vm->pop_inline();
        if (!script_value_decode(&v, &rc[1], &i, &f)) {
            vm->throw_error(0xe);
            return;
        }
    }
    ((B473a40 *)g_5a9e04)->tooltip_set_borders(rc);
}
