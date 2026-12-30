#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2d_p3.h"
void __cdecl op_getarmyinplayergroup(GameScript *vm)
{
    int a, b, c;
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
            vm->raise_error(0xe);
            return;
        }
    }
    {
        int i;
        float f;
        ScriptValue v = ((W2c1VM *)vm)->pop_raise_inline();
        if (!script_value_decode(&v, &c, &i, &f)) {
            vm->raise_error(0xe);
            return;
        }
    }
    EngPlayerRec *p = (c >= 0 && c < 16) ? &g_players[c] : 0;
    if (p == 0) {
        vm->set_error_message(msg_no_player);
        return;
    }
    B498aa0 *q = (B498aa0 *)((char *)p + (5928));
    if (q != 0) {
        int r = q->f498aa0(b, a);
        VM_PUSH_LOCALVAL(vm, 1, r);
    } else {
        vm->set_error_message(g_55c71c);
    }
}
