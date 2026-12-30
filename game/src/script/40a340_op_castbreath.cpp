#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4a_p4.h"
#include "../../include/lom/lp64.h"
void __cdecl op_castbreath(GameScript *vm)
{
    EngUnit *a;
    EngUnit *b;
    if (!fetch_unit(vm, &a)) {
        W4A4_PUSHRET(vm, 0);
    } else if (!fetch_unit(vm, &b)) {
        W4A4_PUSHRET(vm, 0);
    } else if (((W4a4B52b1d0 *)((char *)b + (384)))->unit_can_cast_breath() == 0) {
        W4A4_PUSHRET(vm, 0);
    } else {
        ((W4a4B409c00 *)&g_state)->f409c00(LOM_P2I(b), LOM_P2I(a));
        W4A4_PUSHRET(vm, -1);
    }
    vm->throw_error(3);
}
