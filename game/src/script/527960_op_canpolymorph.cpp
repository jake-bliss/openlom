#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap230.h"

#include "../../include/lom/game/script/ops_w3a4.h"
#include "../../include/lom/uslot.h"
void __cdecl canpolymorph_q(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    int a;
    if (!vmc_dec_int(&v, &a)) {
        vm->throw_error(0xe);
        return;
    }
    EngUnit *u;
    int idx;
    if (!fetch_unit2(vm, &u, &idx))
        return;
    int r = ((B527330 *)(USLOT(u, idx)))->unit_can_polymorph(u, idx, a);
    VM_PUSH_LOCALVAL(vm, 1, r ? -1 : 0);
}
