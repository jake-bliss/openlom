#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2c.h"
void __cdecl op_numparties(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    int n;
    if (!vmc_dec_int(&v, &n)) {
        vm->raise_error(0xe);
        return;
    }
    EngPlayerRec *p = (n >= 0 && n < 16) ? &g_players[n] : 0;
    if (p != 0) {
        int r = ((B4bded0 *)p)->player_count_parties();
        VM_PUSH_LOCALVAL(vm, 1, r);
    }
}
