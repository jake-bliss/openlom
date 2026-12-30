#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w3a4.h"
void __cdecl op_combat_numgroupinarmy(GameScript *vm)
{
    GameScript *g = vm;
    EngUnit *un;
    if (fetch_unit(g, &un)) {
        int r = ((B4e7300 *)un)->army_layout_unit_groups() + 1;
        VM_PUSH_LOCALVAL(g, 1, r);
    }
}
