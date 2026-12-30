#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap230.h"

#include "../../include/lom/game/script/ops_w2b.h"
#include "../../include/lom/uslot.h"
void __cdecl op_isairunit(GameScript *vm)
{
    EngUnit *u;
    int idx;
    if (fetch_unit2(vm, &u, &idx)) {
        if (((B521e30 *)(USLOT(u, idx)))->f521e30()) {
            VM_PUSH_LOCALVAL(vm, 1, -1);
        } else {
            VM_PUSH_LOCALVAL(vm, 1, 0);
        }
    }
}
