#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap230.h"

#include "../../include/lom/game/script/ops_w2a.h"
#include "../../include/lom/uslot.h"
void __cdecl op_ispolymorphed(GameScript *vm)
{LOM_UNSHIFTED("src/vm/527a70_op_ispolymorphed.cpp: view unknown step: V:__Z16op_ispolymorphedP10GameScript:u~6:55860@src/vm/527a70_op_ispolymorphed.cpp + 0x0 as A:__ZN5G12Sl23unit_set_special_effectEii:t");
    EngUnit *u;
    int idx;
    if (fetch_unit2(vm, &u, &idx)) {
        int r = ((W2Ar *)(USLOT(u, idx)))->unit_is_polymorphed();
        VM_PUSH_LOCALVAL(vm, 1, (r ? -1 : 0));
    }
}
