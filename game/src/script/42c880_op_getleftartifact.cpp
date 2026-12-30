#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap212.h"

#include "../../include/lom/game/script/ops_w4a_p4.h"
#include "../../include/lom/uslot.h"
void __cdecl op_getleftartifact(GameScript *vm)
{LOM_UNSHIFTED("src/vm/42c880_op_getleftartifact.cpp: view unknown step: V:__Z18op_getleftartifactP10GameScript:u~8:81598@src/vm/42c880_op_getleftartifact.cpp + 0x0 as T:G1DS12@src/eng/428c10_art_list_find_left_hand.cpp");
    EngUnit *u;
    int idx;
    if (!((W4a4B530200 *)g_584ae8_p())->sel_get_army_and_unit(&u, &idx)) {
        vm->set_error_message(g_555e38);
        W4A4_PUSHRET(vm, -1);
    } else {
        int *p = ((B428c10 *)(USLOT(u, idx)))->f428c10();
        if (p == 0) {
            W4A4_PUSHRET(vm, -1);
        } else {
            W4A4_PUSHRET(vm, p[3]);
        }
    }
    vm->throw_error(3);
}
