#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap230.h"

#include "../../include/lom/game/script/ops_w2a.h"
#include "../../include/lom/uslot.h"
void __cdecl op_setheir(GameScript *vm)
{LOM_UNSHIFTED("src/vm/4e6f90_op_setheir.cpp: view unknown step: V:__Z10op_setheirP10GameScript:u~4:55830@src/vm/4e6f90_op_setheir.cpp + 0x0 as A:__ZN5G12Sl7f529140Ev:t");
    EngUnit *u;
    int idx;
    if (fetch_unit2(vm, &u, &idx))
        ((W2Ar *)(USLOT(u, idx)))->unit_set_heir_flag(1);
}
