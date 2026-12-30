#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap230.h"

#include "../../include/lom/game/script/ops_w4a_p3.h"
#include "../../include/lom/uslot.h"
void __cdecl op_getunitmana(GameScript *vm)
{LOM_UNSHIFTED("src/vm/44c340_op_getunitmana.cpp: view unknown step: V:__Z14op_getunitmanaP10GameScript:u~8:79654@src/vm/44c340_op_getunitmana.cpp + 0x0 as A:__ZN5G12Sl7f529140Ev:t");
    EngUnit *u;
    int idx;
    if (fetch_unit2(vm, &u, &idx)) {
        if (((W4a3B529140 *)(USLOT(u, idx)))->f529140() == 0) {
            VM_PUSH_LOCALVAL(vm, 1, -1);
        } else {
            int *p = ((W4a3B529140 *)(USLOT(u, idx)))->f529180();
            if (p == 0) {
                VM_PUSH_LOCALVAL(vm, 1, -1);
            } else {
                VM_PUSH_LOCALVAL(vm, 1, p[( 10 )]);
            }
        }
    }
}
