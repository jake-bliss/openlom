#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap212.h"

#include "../../include/lom/game/script/ops_w4a_p4.h"
#include "../../include/lom/uslot.h"
void __cdecl op_canuserightartifact(GameScript *vm)
{LOM_UNSHIFTED("src/vm/42c7a0_op_canuserightartifact.cpp: view unknown step: V:__Z22op_canuserightartifactP10GameScript:u~8:81618@src/vm/42c7a0_op_canuserightartifact.cpp + 0x0 as T:G1DS12@src/eng/428c10_art_list_find_left_hand.cpp");
    EngUnit *u;
    int idx;
    if (!((W4a4B530200 *)g_584ae8_p())->sel_get_army_and_unit(&u, &idx)) {
        vm->set_error_message(g_555e38);
    } else {
        int *p = ((B428c40 *)(USLOT(u, idx)))->f428c40();
        if (p != 0) {
            int r = ((W4a4B42c500 *)p)->art_unit_can_use_spell(u->real_id, idx, 1);
            W4A4_PUSHRET(vm, r ? -1 : 0);
            vm->throw_error(3);
            return;
        }
    }
    W4A4_PUSHRET(vm, 0);
    vm->throw_error(3);
}
