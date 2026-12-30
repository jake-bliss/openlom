#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2c.h"
void __cdecl op_numinitiates(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    int id;
    if (!vmc_dec_int_tp(v.tag, v.i, &id)) {
        vm->raise_error(0xe);
        return;
    }
    EngPlayerRec *p = (id >= 0 && id < 16) ? &g_players[id] : 0;
    if (p != 0) {
        int r = ((B4bfdf0 *)p)->player_sum_initiates();
        VM_PUSH_LOCALVAL(vm, 1, r);
    }
}
