#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap230.h"

#include "../../include/lom/game/script/ops_w2c.h"
#include "../../include/lom/game/script/ops_w2d_p2.h"
#include "../../include/lom/uslot.h"
void __cdecl op_needhealing(GameScript *vm)
{LOM_UNSHIFTED("src/vm/4268b0_op_needhealing.cpp: view unknown step: V:__Z14op_needhealingP10GameScript:u~11:72101@src/vm/4268b0_op_needhealing.cpp + 0x0 as A:__ZN5G12Sl23unit_set_special_effectEii:t");
    int pct;
    ScriptValue v = vm->pop_inline();
    if (!vmc_dec_int(&v, &pct)) {
        vm->raise_error(0xe);
        return;
    }
    EngUnit *u;
    int idx;
    if (!fetch_unit2(vm, &u, &idx))
        return;
    int a, b;
    ((B522000 *)(USLOT(u, idx)))->f522000(&a, &b);
    GameScript *s = g_vm_5a7b78;
    if (a * 100 / b < pct) {
        VM_PUSH_LOCALVAL(s, 1, -1);
    } else {
        VM_PUSH_LOCALVAL(s, 1, 0);
    }
}
