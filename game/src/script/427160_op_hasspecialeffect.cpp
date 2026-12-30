#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2a.h"
void __cdecl op_hasspecialeffect(GameScript *vm)
{
    EngUnit *u;
    int idx;
    if (!fetch_unit2(vm, &u, &idx)) {
        VM_PUSH_LOCALVAL(vm, 1, 0);
        return;
    }
    int r = ((W2U *)u)->army_unit_has_special_effect(idx) ? -1 : 0;
    VM_PUSH_LOCALVAL(vm, 1, r);
}
