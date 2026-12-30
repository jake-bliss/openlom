#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2d_p3.h"
void __cdecl op_addbestetaattackrequest(GameScript *vm)
{
    int a, b, c, d;
    {
        int i;
        float f;
        ScriptValue v = ((W2c1VM *)vm)->pop_raise_inline();
        if (!script_value_decode(&v, &a, &i, &f)) {
            vm->raise_error(0xe);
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
            vm->throw_error(0xe);
            return;
        }
    }
    EngPlayerRec *p = (d >= 0 && d < 16) ? &g_players[d] : 0;
    if (p == 0) {
        vm->set_error_message(opsa_msg_573e68);
        return;
    }
    ((B437310 *)g_5ccedc)->ai_add_best_eta_attack_request(d, c, b, a);
}
