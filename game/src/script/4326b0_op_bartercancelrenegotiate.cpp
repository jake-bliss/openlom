extern "C" void *memcpy(void *, const void *, decltype(sizeof 0));
#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4a_p3.h"
void __cdecl op_bartercancelrenegotiate(GameScript *vm)
{
    int id = ((volatile Rec400 *)g_5a7d90)[local_player_record_index].f0;
    W4a3Bs save = *(W4a3Bs *)g_584cd4;
    if (((W4a3B4322b0 *)g_584cd4)->barter_set_state_cancel_renegotiate(id))
        ((W4a3B431a10 *)g_5aa12c)->barter_send_state(g_584cd4);
    else
        vm->set_error_message(g_555ff0);
    *(W4a3Bs *)g_584cd4 = save;
}
