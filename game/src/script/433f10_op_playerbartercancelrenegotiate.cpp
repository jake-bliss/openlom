extern "C" void *memcpy(void *, const void *, decltype(sizeof 0));
#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4a_p3.h"
void __cdecl op_playerbartercancelrenegotiate(GameScript *vm)
{
    int id;
    ScriptValue v = vm->pop_inline();
    if (!vmc_dec_int(&v, &id)) {
        vm->throw_error(0xe);
        return;
    }
    W4a3Bs save = *(W4a3Bs *)g_584cd4;
    if (((W4a3B4322b0 *)g_584cd4)->barter_set_state_cancel_renegotiate(id))
        ((W4a3B431a10 *)g_5aa12c)->barter_send_state(g_584cd4);
    else
        vm->set_error_message(g_555ff0);
    *(W4a3Bs *)g_584cd4 = save;
}
