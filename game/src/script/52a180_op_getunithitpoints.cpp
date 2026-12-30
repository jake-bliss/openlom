#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap230.h"

#include "../../include/lom/game/script/ops_w2a.h"
#include "../../include/lom/uslot.h"
void __cdecl op_getunithitpoints(GameScript *vm)
{LOM_UNSHIFTED("src/vm/52a180_op_getunithitpoints.cpp: view unknown step: V:__Z19op_getunithitpointsP10GameScript:u~7:55875@src/vm/52a180_op_getunithitpoints.cpp + 0x0 as A:__ZN5G12Sl21unit_get_figure_groupEv:t");
    EngUnit *u;
    int idx;
    if (!fetch_unit2(vm, &u, &idx))
        return;
    int r = ((W2Ar *)(USLOT(u, idx)))->f521fc0();
    GameScript *g = g_vm_5a7b78;
    VM_PUSH_LOCALVAL(g, 1, r);
}
