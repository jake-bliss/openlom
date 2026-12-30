#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap230.h"

#include "../../include/lom/game/script/machine.h"
#include "../../include/lom/uslot.h"
void __cdecl op_getchampionname(GameScript *vm)
{
    EngUnit *u;
    int idx;
    if (fetch_unit2(vm, &u, &idx)) {
        ScriptValue v;
        v.tag = 8;
        v.s = (char *)u + LOM_USLOTF(idx, 0xec);
        int n = vm->sp;
        if (n != 0) {
            n--;
            vm->sp = n;
            vm->stack[n] = v;
        } else {
            vm->throw_error(3);
        }
    }
}
