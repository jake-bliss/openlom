#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap230.h"

#include "../../include/lom/game/script/ops_w2d_p3.h"
#include "../../include/lom/uslot.h"
void __cdecl op_isgeneralspell(GameScript *vm)
{LOM_UNSHIFTED("src/vm/425c90_op_isgeneralspell.cpp: view unknown step: V:__Z17op_isgeneralspellP10GameScript:u~5:71858@src/vm/425c90_op_isgeneralspell.cpp + 0x0 as T:G1DS4@src/eng/4287c0_art_has_type_4287c0.cpp");
    int spell;
    EngUnit *u;
    int idx;
    {
        int i1;
        float f1;
        ScriptValue v = ((W2c1VM *)vm)->pop_raise_inline();
        if (!script_value_decode(&v, &spell, &i1, &f1)) {
            vm->throw_error(0xe);
            return;
        }
    }
    if (fetch_unit2(vm, &u, &idx)) {
        if (((B529360 *)(USLOT(u, idx)))->f529360(2, 2, spell)) {
            VM_PUSH_LOCALVAL(vm, 1, -1);
        } else if (((B529360 *)(USLOT(u, idx)))->f529360(2, 1, spell)) {
            VM_PUSH_LOCALVAL(vm, 1, -1);
        } else {
            VM_PUSH_LOCALVAL(vm, 1, 0);
        }
    }
}
