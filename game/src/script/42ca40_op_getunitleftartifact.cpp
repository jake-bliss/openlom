#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap230.h"

#include "../../include/lom/game/script/ops_w2b.h"
#include "../../include/lom/uslot.h"
void __cdecl op_getunitleftartifact(GameScript *vm)
{LOM_UNSHIFTED("src/vm/42ca40_op_getunitleftartifact.cpp: view unknown step: V:__Z22op_getunitleftartifactP10GameScript:u~7:62849@src/vm/42ca40_op_getunitleftartifact.cpp + 0x0 as T:G1DS12@src/eng/428c10_art_list_find_left_hand.cpp");
    EngUnit *u;
    int idx;
    if (fetch_unit2(vm, &u, &idx)) {
        int *p = ((B428c10 *)(USLOT(u, idx)))->f428c10();
        if (p == 0) {
            VM_PUSH_LOCALVAL(vm, 1, -1);
        } else {
            VM_PUSH_LOCALVAL(vm, 1, p[3]);
        }
    }
}
