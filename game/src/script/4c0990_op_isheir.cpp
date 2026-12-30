#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap230.h"

#include "../../include/lom/game/script/ops_w2a.h"
#include "../../include/lom/uslot.h"
void __cdecl op_isheir(GameScript *vm)
{LOM_UNSHIFTED("src/vm/4c0990_op_isheir.cpp: view unknown step: V:__Z9op_isheirP10GameScript:u~6:55825@src/vm/4c0990_op_isheir.cpp + 0x0 as A:__ZN5G12Sl12unit_is_heirEv:t");
    EngUnit *u;
    int idx;
    if (fetch_unit2(vm, &u, &idx)) {
        int r = ((W2Ar *)(USLOT(u, idx)))->unit_is_heir();
        VM_PUSH_LOCALVAL(vm, 1, (r ? -1 : 0));
    }
}
