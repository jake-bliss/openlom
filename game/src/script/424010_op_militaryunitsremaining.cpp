#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2a.h"
void __cdecl op_militaryunitsremaining(GameScript *vm)
{
    EngUnit *u;
    int idx;
    if (fetch_unit2(vm, &u, &idx)) {
        int r = ((W2U *)u)->army_unit_military_units_remaining(idx);
        VM_PUSH_LOCALVAL(vm, 1, r);
    }
}
