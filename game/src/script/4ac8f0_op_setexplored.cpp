#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2d.h"
void __cdecl op_setexplored(GameScript *vm)
{
    int a, b, c;
    float ff[2];
    {
        ScriptValue v = ((W2d1VM *)vm)->pop_raise_inline();
        if (!script_value_decode(&v, &a, (int *)&ff[1], &ff[0]))
            goto err;
    }
    {
        ScriptValue w = ((W2d1VM *)vm)->pop_raise_inline();
        if (!script_value_decode(&w, &b, (int *)&ff[0], &ff[1]))
            goto err;
    }
    {
        ScriptValue x = vm->pop_inline();
        if (!script_value_decode(&x, &c, (int *)&ff[0], &ff[1]))
            goto err;
    }
    ((B4abe80 *)g_5ae958)->map_set_loc_explored(c, b, a);
    return;
err:
    vm->throw_error(0xe);
}
