#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2a.h"
void __cdecl op_armyresponsecode(GameScript *vm)
{
    EngUnit *u;
    if (fetch_unit(vm, &u)) {
        int t;
        int *p = (int *)((W2U *)u)->army_find_champion_with_brain(&t);
        if (p == 0) {
            VM_PUSH_LOCALVAL(vm, 1, -1);
        } else {
            VM_PUSH_LOCALVAL(vm, 1, *p);
        }
    }
}
