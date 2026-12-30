#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap230.h"

#include "../../include/lom/game/script/ops_w4a_p4.h"
#include "../../include/lom/uslot.h"
void __cdecl op_unpolymorph(GameScript *vm)
{LOM_UNSHIFTED("src/vm/527b70_op_unpolymorph.cpp: view unknown step: V:__Z14op_unpolymorphP10GameScript:u~6:81578@src/vm/527b70_op_unpolymorph.cpp + 0x0 as A:__ZN5G12Sl23unit_set_special_effectEii:t");
    EngUnit *u;
    int idx;
    if (fetch_unit2(vm, &u, &idx)) {
        int r = ((W4a4B527860 *)(USLOT(u, idx)))->unit_is_polymorphed();
        VM_PUSH_LOCALVAL(vm, 1, r ? -1 : 0);
        ((W4a4B5278d0 *)&g_state)->f5278d0(u->real_id, idx);
    }
}
