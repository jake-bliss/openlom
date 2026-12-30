#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap230.h"

#include "../../include/lom/game/script/ops_h_c.h"
#include "../../include/lom/uslot.h"
void __cdecl op_isboat_q(GameScript *vm)
{
    EngUnit *u;
    int idx;
    if (fetch_unit2(vm, &u, &idx)) {
        int r = ((OhcSlot *)(USLOT(u, idx)))->f415470() ? -1 : 0;
        VM_PUSH_LOCALVAL(vm, 1, r);
    }
}
