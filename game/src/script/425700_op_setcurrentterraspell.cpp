#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap212.h"

#include "../../include/lom/game/script/ops_w4a_p1.h"
#include "../../include/lom/uslot.h"
void __cdecl op_setcurrentterraspell(GameScript *vm)
{LOM_UNSHIFTED("src/vm/425700_op_setcurrentterraspell.cpp: view unknown step: V:__Z23op_setcurrentterraspellP10GameScript:o~4:79889@src/vm/425700_op_setcurrentterraspell.cpp + 0x0 as A:__ZN5G12Sl7f529140Ev:t");
    ScriptValue v = vm->pop_inline();
    int a;
    if (!vmc_dec_int(&v, &a)) {
        vm->throw_error(0xe);
        return;
    }
    void *o;
    int idx;
    if (((W4a1B530200 *)&g_584ae8)->sel_get_army_and_unit(&o, &idx))
        ((W4a1SpellSet *)(USLOT(o, idx)))->f529440(a);
}
