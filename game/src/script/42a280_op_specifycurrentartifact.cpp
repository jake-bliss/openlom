#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap230.h"

#include "../../include/lom/game/script/ops_w2c.h"
#include "../../include/lom/uslot.h"
void __cdecl op_specifycurrentartifact(GameScript *vm)
{LOM_UNSHIFTED("src/vm/42a280_op_specifycurrentartifact.cpp: view unknown step: V:__Z25op_specifycurrentartifactP10GameScript:u~3:70252@src/vm/42a280_op_specifycurrentartifact.cpp + 0x0 as A:__ZN7G1DSelf20art_list_find_by_keyEi:t");
    ScriptValue v = vm->pop_inline();
    int art;
    EngUnit *u;
    int idx;
    if (!vmc_dec_int_tp(v.tag, v.i, &art)) {
        vm->throw_error(0xe);
        return;
    }
    if (fetch_unit2(vm, &u, &idx)) {
        char *a = ((B428840 *)(USLOT(u, idx)))->art_list_find_by_key(art);
        if (a == 0) {
            vm->set_error_message(g_555de4);
            return;
        }
        g_555d74 = lom_cld(8, &(u->real_id));
        g_555d70 = idx;
        g_5788c4 = (B428f70 *)a;
        current_artifact_id = art;
    }
}
