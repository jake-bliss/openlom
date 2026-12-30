#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap230.h"

#include "../../include/lom/game/script/ops_w2b.h"
#include "../../include/lom/uslot.h"
void __cdecl op_autocalcsethitpoints(GameScript *vm)
{LOM_UNSHIFTED("src/vm/529070_op_autocalcsethitpoints.cpp: view unknown step: V:__Z23op_autocalcsethitpointsP10GameScript:u~4:63000@src/vm/529070_op_autocalcsethitpoints.cpp + 0x0 as A:__ZN5G12Sl21unit_get_figure_groupEv:t");
    ScriptValue v = vm->pop_inline();
    int id;
    if (!vmc_dec_int_tp(v.tag, v.i, &id)) {
        vm->throw_error(0xe);
        return;
    }
    EngUnit *u;
    int idx;
    if (fetch_unit2(vm, &u, &idx))
        ((B528ff0 *)(USLOT(u, idx)))->unit_set_hit_points(id);
}
