#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2d_p3.h"
#include "../../include/lom/engplayer.h"
void __cdecl op_nsetplayerdata(GameScript *vm)
{
    int a, b, c;
    EngPlayer *p;
    {
        int i1;
        float f1;
        ScriptValue v = ((W2c1VM *)vm)->pop_raise_inline();
        if (!script_value_decode(&v, &i1, &a, &f1))
            goto err;
    }
    {
        int i2;
        float f2;
        ScriptValue v = ((W2c1VM *)vm)->pop_raise_inline();
        if (!script_value_decode(&v, &b, &i2, &f2))
            goto err;
    }
    {
        int i3;
        float f3;
        ScriptValue v = vm->pop_inline();
        if (!script_value_decode(&v, &c, &i3, &f3)) {
err:
            vm->throw_error(0xe);
            return;
        }
    }
    if (fetch_player(vm, &p))
        ((B4bebc0 *)g_5aa12c)->player_send_set_data(*(int *)((char *)p + (5872)), c, b, a);
}
