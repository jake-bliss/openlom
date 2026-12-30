#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w3a1.h"
#include "../../include/lom/lp64.h"
void __cdecl op_numspellsunitcancast(GameScript *vm)
{
    lom_iptr u;
    int idx;
    if (fetch_unit2(vm, (EngUnit **)&u, &idx)) {
        int r = ((B4235e0 *)u)->army_unit_count_castable_spells(idx);
        VM_PUSH_LOCALVAL(vm, 1, r);
    }
}
