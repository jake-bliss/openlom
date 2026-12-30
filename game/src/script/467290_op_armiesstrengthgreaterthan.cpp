#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w3a1.h"
void __cdecl op_armiesstrengthgreaterthan(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    int a;
    if (!vmc_dec_int(&v, &a)) {
        vm->raise_error(0xe);
        return;
    }
    int pl = g_5577c8;
    int opp = combat_attacker_player;
    if (opp == pl)
        opp = combat_defender_player;
    if (((B406810 *)g_5ae958)->f406810(pl, opp, a, 1) != 0) {
        VM_PUSH_LOCALVAL(vm, 1, -1);
    } else {
        VM_PUSH_LOCALVAL(vm, 1, 0);
    }
}
