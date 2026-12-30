#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2a.h"
void __cdecl op_numunitgroups(GameScript *vm)
{
    EngUnit *u;
    if (fetch_unit(vm, &u)) {
        int r = ((W2U *)u)->army_unit_group_count();
        VM_PUSH_LOCALVAL(vm, 1, r);
    }
}
