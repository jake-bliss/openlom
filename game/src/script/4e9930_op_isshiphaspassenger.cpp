#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap230.h"

#include "../../include/lom/game/script/ops_w4a_p3.h"
#include "../../include/lom/uslot.h"
void __cdecl op_isshiphaspassenger(GameScript *vm)
{
    EngUnit *u;
    int idx;
    if (fetch_unit2(vm, &u, &idx)) {
        if (((W4a3B415470 *)(USLOT(u, idx)))->f415470() != 0) {
            if (((W4a3B4e7250 *)u)->f4e7250(idx) > 0) {
                VM_PUSH_LOCALVAL(vm, 1, -1);
            } else {
                VM_PUSH_LOCALVAL(vm, 1, 0);
            }
        } else {
            VM_PUSH_LOCALVAL(vm, 1, 0);
        }
    }
}
