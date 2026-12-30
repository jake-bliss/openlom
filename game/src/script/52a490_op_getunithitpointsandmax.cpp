#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap230.h"

#include "../../include/lom/game/script/ops_w2b.h"
#include "../../include/lom/uslot.h"
void __cdecl op_getunithitpointsandmax(GameScript *vm)
{LOM_UNSHIFTED("src/vm/52a490_op_getunithitpointsandmax.cpp: view unknown step: V:__Z25op_getunithitpointsandmaxP10GameScript:u~10:62864@src/vm/52a490_op_getunithitpointsandmax.cpp + 0x0 as A:__ZN5G12Sl23unit_set_special_effectEii:t");
    EngUnit *u;
    int idx;
    if (!fetch_unit2(vm, &u, &idx))
        return;
    int hp, mx;
    ((B522000 *)(USLOT(u, idx)))->f522000(&hp, &mx);
    VM_PUSH_LOCALVAL(vm, 1, hp);
    VM_PUSH_LOCALVAL(vm, 1, mx);
}
