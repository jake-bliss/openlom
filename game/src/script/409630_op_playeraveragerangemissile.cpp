#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w3a1.h"
void __cdecl op_playeraveragerangemissile(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    int a;
    if (!vmc_dec_int(&v, &a)) {
        vm->throw_error(0xe);
        return;
    }
    int r;
    if (combat_attacker_player == a) {
        r = ((B409550 *)g_5ae958)->f409550(combat_attacker_player);
    } else if (combat_defender_player == a) {
        r = ((B409550 *)g_5ae958)->f409550(combat_defender_player);
    } else {
        vm->set_error_message(g_555710);
        r = 0;
    }
    VM_PUSH_LOCALVAL(vm, 1, r);
}
