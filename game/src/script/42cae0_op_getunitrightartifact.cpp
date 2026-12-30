#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap230.h"

#include "../../include/lom/game/script/ops_w2b.h"
#include "../../include/lom/uslot.h"
void __cdecl op_getunitrightartifact(GameScript *vm)
{LOM_UNSHIFTED("src/vm/42cae0_op_getunitrightartifact.cpp: view unknown step: V:__Z23op_getunitrightartifactP10GameScript:u~7:62854@src/vm/42cae0_op_getunitrightartifact.cpp + 0x0 as T:G1DS12@src/eng/428c10_art_list_find_left_hand.cpp");
    EngUnit *u;
    int idx;
    if (fetch_unit2(vm, &u, &idx)) {
        int *p = ((B428c40 *)(USLOT(u, idx)))->f428c40();
        if (p == 0) {
            VM_PUSH_LOCALVAL(vm, 1, -1);
        } else {
            VM_PUSH_LOCALVAL(vm, 1, p[3]);
        }
    }
}
