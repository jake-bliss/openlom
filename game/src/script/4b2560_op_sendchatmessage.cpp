#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4b2.h"
void __cdecl op_sendchatmessage(GameScript *vm)
{
    char *s;
    int n;
    {
        ScriptValue a = vm->pop_inline();
        int err = vm->error_code;
        vm->error_code = 0;
        vm->error_aux = 0;
        if (err != 0) {
            s = 0;
        } else if ((char)a.tag != 8) {
            vm->throw_error(0xe);
            s = 0;
        } else {
            s = a.s;
        }
    }
    {
        ScriptValue t = vm->pop_inline();
        if (!vmc_dec_int_v(t, &n)) {
            vm->throw_error(0xe);
            return;
        }
    }
    c3_sprintf(g_5aa264, str_format_s, s);
    g_5aa25c = n;
    ((GameState *)g_5aa12c)->net_send_chat_packet();
}
