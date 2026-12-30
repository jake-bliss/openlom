#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap212.h"

#include "../../include/lom/game/script/ops_w4a_p1.h"
#include "../../include/lom/uslot.h"
void __cdecl op_setcurrentgeneralspell(GameScript *vm)
{LOM_UNSHIFTED("src/vm/4257d0_op_setcurrentgeneralspell.cpp: view unknown step: V:__Z25op_setcurrentgeneralspellP10GameScript:o~4:79899@src/vm/4257d0_op_setcurrentgeneralspell.cpp + 0x0 as A:__ZN5G12Sl7f529140Ev:t");
    ScriptValue v = vm->pop_inline();
    int a;
    if (!vmc_dec_int(&v, &a)) {
        vm->throw_error(0xe);
        return;
    }
    void *o;
    int idx;
    if (((W4a1B530200 *)&g_584ae8)->sel_get_army_and_unit(&o, &idx))
        ((W4a1SpellSet *)(USLOT(o, idx)))->f529460(a);
}
