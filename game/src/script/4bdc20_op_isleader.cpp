#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap230.h"

#include "../../include/lom/game/script/ops_w2a.h"
#include "../../include/lom/uslot.h"
void __cdecl op_isleader(GameScript *vm)
{LOM_UNSHIFTED("src/vm/4bdc20_op_isleader.cpp: view unknown step: V:__Z11op_isleaderP10GameScript:u~6:55835@src/vm/4bdc20_op_isleader.cpp + 0x0 as A:__ZN5G12Sl7f529140Ev:t");
    EngUnit *u;
    int idx;
    if (fetch_unit2(vm, &u, &idx)) {
        int r = ((W2Ar *)(USLOT(u, idx)))->unit_is_leader();
        VM_PUSH_LOCALVAL(vm, 1, (r ? -1 : 0));
    }
}
