#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap230.h"

#include "../../include/lom/game/script/ops_w2c.h"
#include "../../include/lom/uslot.h"
void __cdecl op_isattackspell(GameScript *vm)
{LOM_UNSHIFTED("src/vm/4258a0_op_isattackspell.cpp: view unknown step: V:__Z16op_isattackspellP10GameScript:u~4:70209@src/vm/4258a0_op_isattackspell.cpp + 0x0 as T:G1DS4@src/eng/4287c0_art_has_type_4287c0.cpp");
    ScriptValue v = vm->pop_inline();
    int spell;
    EngUnit *u;
    int idx;
    if (!vmc_dec_int_tp(v.tag, v.i, &spell)) {
        vm->raise_error(0xe);
        return;
    }
    if (fetch_unit2(vm, &u, &idx)) {
        if (((B529360 *)(USLOT(u, idx)))->f529360(1, 0, spell)) {
            VM_PUSH_LOCALVAL(vm, 1, -1);
        } else {
            VM_PUSH_LOCALVAL(vm, 1, 0);
        }
    }
}
