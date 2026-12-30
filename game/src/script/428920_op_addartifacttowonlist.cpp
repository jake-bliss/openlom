#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap230.h"

#include "../../include/lom/game/script/ops_w4a_p4.h"
#include "../../include/lom/uslot.h"
void __cdecl op_addartifacttowonlist(GameScript *vm)
{LOM_UNSHIFTED("src/vm/428920_op_addartifacttowonlist.cpp: view unknown step: V:__Z23op_addartifacttowonlistP10GameScript:u~5:81756@src/vm/428920_op_addartifacttowonlist.cpp + 0x0 as A:__ZN7G1DSelf20art_list_find_by_keyEi:t");
    ScriptValue v = vm->pop_inline();
    int n;
    if (!vmc_dec_int(&v, &n)) {
        vm->throw_error(0xe);
        return;
    }
    EngUnit *u;
    int idx;
    if (fetch_unit2(vm, &u, &idx)) {
        int *p = ((W4a4B428840 *)(USLOT(u, idx)))->art_list_find_by_key(n);
        if (p == 0) {
            vm->set_error_message(g_555da0);
            return;
        }
        if (((W4a4B4288e0 *)&g_state)->f4288e0(p) == 0)
            vm->set_error_message(g_555d78);
    }
}
