extern "C" void *memcpy(void *, const void *, decltype(sizeof 0));
#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4a_p3.h"
#include "lom_enhanced_game.h"
void __cdecl op_playerbarternotinterested(GameScript *vm)
{
    int id;
    ScriptValue v = vm->pop_inline();
    if (!vmc_dec_int(&v, &id)) {
        vm->throw_error(0xe);
        return;
    }
    lom_trade_offer_restore(g_584cd4);
    W4a3Bs save = *(W4a3Bs *)g_584cd4;
    if (((W4a3B432230 *)g_584cd4)->barter_set_state_not_interested(id))
        ((W4a3B431a10 *)g_5aa12c)->barter_send_state(g_584cd4);
    else
        vm->set_error_message(g_555ff0);
    *(W4a3Bs *)g_584cd4 = save;
}
