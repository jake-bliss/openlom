#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2a.h"
void __cdecl op_armyhasbrain(GameScript *vm)
{
    EngUnit *u;
    if (fetch_unit(vm, &u)) {
        int t;
        int r = ((W2U *)u)->army_find_champion_with_brain(&t) ? -1 : 0;
        VM_PUSH_LOCALVAL(vm, 1, r);
    }
}
