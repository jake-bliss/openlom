#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap230.h"

#include "../../include/lom/game/script/ops_w3a4.h"
#include "../../include/lom/uslot.h"
void __cdecl op_unitdex(GameScript *vm)
{LOM_UNSHIFTED("src/vm/5076f0_op_unitdex.cpp: view unknown step: V:__Z10op_unitdexP10GameScript:u~7:73010@src/vm/5076f0_op_unitdex.cpp + 0x0 as A:__ZN5G12Sl23unit_set_special_effectEii:t");
    EngUnit *u;
    int idx;
    if (!fetch_unit2(vm, &u, &idx))
        return;
    int out;
    ((B527e90 *)(USLOT(u, idx)))->unit_get_attr_total(3, &out);
    VM_PUSH_LOCALVAL(vm, 1, out);
}
