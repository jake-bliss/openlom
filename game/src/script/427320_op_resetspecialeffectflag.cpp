#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap230.h"

#include "../../include/lom/game/script/ops_w2c.h"
#include "../../include/lom/uslot.h"
void __cdecl op_resetspecialeffectflag(GameScript *vm)
{LOM_UNSHIFTED("src/vm/427320_op_resetspecialeffectflag.cpp: view unknown step: V:__Z25op_resetspecialeffectflagP10GameScript:u~3:70253@src/vm/427320_op_resetspecialeffectflag.cpp + 0x0 as A:__ZN5G12Sl23unit_set_special_effectEii:t");
    ScriptValue v = vm->pop_inline();
    int flag;
    EngUnit *u;
    int idx;
    if (!vmc_dec_int_tp(v.tag, v.i, &flag)) {
        vm->raise_error(0xe);
        goto fail;
    }
    if (!fetch_unit2(vm, &u, &idx)) {
    fail:
        VM_PUSH_LOCALVAL(vm, 1, 0);
        return;
    }
    ((B52b090 *)(USLOT(u, idx)))->unit_set_special_effect(flag, 0);
}
