#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap230.h"

#include "../../include/lom/game/script/ops_w2a.h"
#include "../../include/lom/uslot.h"
void __cdecl op_originalunittype(GameScript *vm)
{LOM_UNSHIFTED("src/vm/527af0_op_originalunittype.cpp: view unknown step: V:__Z19op_originalunittypeP10GameScript:u~6:55875@src/vm/527af0_op_originalunittype.cpp + 0x0 as A:__ZN5G12Sl22unit_get_original_typeEv:t");
    EngUnit *u;
    int idx;
    if (fetch_unit2(vm, &u, &idx)) {
        int r = ((W2Ar *)(USLOT(u, idx)))->unit_get_original_type();
        VM_PUSH_LOCALVAL(vm, 1, r);
    }
}
