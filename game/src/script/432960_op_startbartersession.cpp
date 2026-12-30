#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2a.h"
#include "lom_enhanced_game.h"
void __cdecl op_startbartersession(GameScript *vm)
{
    lom_trade_offer_forget();
    EngUnit *a;
    EngUnit *b;
    if (fetch_unit(vm, &a) && fetch_unit(vm, &b))
        ((W2Bart *)g_584cd4)->barter_session_start(b, a);
}
