#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap230.h"

#include "../../include/lom/game/script/ops_w3a4.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/uslot.h"
void __cdecl op_enumunitmodifiers(GameScript *vm)
{LOM_UNSHIFTED("src/vm/528d60_op_enumunitmodifiers.cpp: view unknown step: V:__Z20op_enumunitmodifiersP10GameScript:u~4:73099@src/vm/528d60_op_enumunitmodifiers.cpp + 0x0 as T:D5Lst@src/eng/5280f0_unit_enum_effects.cpp");
    ScriptValue p = vm->pop_inline();
    EngUnit *u;
    int idx;
    if (fetch_unit2(vm, &u, &idx))
        ((B5280f0 *)(USLOT(u, idx)))->f5280f0(vm, p.tag, LOM_SVV(p));
}
