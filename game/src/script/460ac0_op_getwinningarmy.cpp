#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2b.h"
void __cdecl op_getwinningarmy(GameScript *vm)
{
    int s = ((B50b9a0 *)g_5aa12c)->f50b9a0();
    int r;
    if (s == ((W2bV3c *)combat_attacker_army)->s15())
        r = combat_attacker_army_id;
    else if (s == ((W2bV3c *)combat_defender_army)->s15())
        r = combat_defender_army_id;
    else {
        VM_PUSH_LOCALVAL(vm, 1, -1);
        return;
    }
    VM_PUSH_LOCALVAL(vm, 1, r);
}
