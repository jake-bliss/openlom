#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap212.h"

#include "../../include/lom/game/script/ops_w4a_p4.h"
#include "../../include/lom/uslot.h"
void __cdecl op_getrightartifact(GameScript *vm)
{LOM_UNSHIFTED("src/vm/42c960_op_getrightartifact.cpp: view unknown step: V:__Z19op_getrightartifactP10GameScript:u~8:81603@src/vm/42c960_op_getrightartifact.cpp + 0x0 as T:G1DS12@src/eng/428c10_art_list_find_left_hand.cpp");
    EngUnit *u;
    int idx;
    if (!((W4a4B530200 *)g_584ae8_p())->sel_get_army_and_unit(&u, &idx)) {
        vm->set_error_message(g_555e38);
        W4A4_PUSHRET(vm, -1);
    } else {
        int *p = ((B428c40 *)(USLOT(u, idx)))->f428c40();
        if (p == 0) {
            W4A4_PUSHRET(vm, -1);
        } else {
            W4A4_PUSHRET(vm, p[3]);
        }
    }
    vm->throw_error(3);
}
