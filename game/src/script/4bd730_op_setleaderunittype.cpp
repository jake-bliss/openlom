#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2c.h"
#include "../../include/lom/game/script/ops_w2d_p2.h"
void __cdecl op_setleaderunittype(GameScript *vm)
{
    float fc, f10;
    int a;
    ScriptValue v = vm->pop_inline();
    int b;
    if (!vmc_dec_int(&v, &b)) {
        vm->raise_error(0xe);
        return;
    }
    v = vm->pop_inline();
    if (!script_value_decode(&v, &a, (int *)&f10, &fc)) {
        vm->throw_error(0xe);
        return;
    }
    EngPlayerRec *p = (a >= 0 && a < 16) ? &g_players[a] : 0;
    if (p == 0) {
        vm->set_error_message(g_55d854);
        return;
    }
    if (((B4bd5b0_d2 *)p)->player_set_leader_unit_type(b) == 0)
        vm->set_error_message(g_55d864);
}
