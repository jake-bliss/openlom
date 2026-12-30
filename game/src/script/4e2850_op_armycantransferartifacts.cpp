#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2b.h"
#include "../../include/lom/uslot.h"
void __cdecl op_armycantransferartifacts(GameScript *vm)
{
    EngUnit *u;
    if (fetch_unit(vm, &u)) {
        int i;
        for (i = 0; i < LOM_UCOUNT(u); i++) {
            if (!((B427720 *)u)->army_unit_can_transfer_artifacts(i)) {
                VM_PUSH_LOCALVAL(vm, 1, 0);
                return;
            }
        }
        VM_PUSH_LOCALVAL(vm, 1, -1);
    }
}
