#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w3a2.h"
#include "../../include/lom/lp64.h"
void __cdecl op_movearmy(GameScript *vm)
{
    LOM_SLOT_DECL(vm)
    int a, c;
    float fb, fc;
    GameScript *g = vm;
    ScriptValue v = g->pop_inline();
    if (!vmc_dec_int(&v, &a))
        goto err;
    v = g->pop_inline();
    if (!script_value_decode(&v, LOM_SLOT_ADDR(vm), &c, &fb)) {
        g->throw_error(0xe);
        return;
    }
    v = g->pop_inline();
    if (!vmc_dec_int(&v, &c)) {
err:
        g->raise_error(0xe);
        return;
    }
    if (c < 0) {
        g->set_error_message(g_5729d0);
        return;
    }
    ((B4806b0 *)g_5aa12c)->send_move_army_packet(c, -1, LOM_SLOT(vm), a, 1);
}
