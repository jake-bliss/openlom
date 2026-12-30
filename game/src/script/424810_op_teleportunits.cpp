#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2c.h"
#include "../../include/lom/game/script/ops_w2d_p2.h"
void __cdecl op_teleportunits(GameScript *vm)
{
    float fc, f10;
    int a;
    ScriptValue v = vm->pop_inline();
    int b;
    if (!vmc_dec_int(&v, &b)) {
        vm->raise_error(0xe);
        return;
    }
    v = vm->pop_inline();
    if (!script_value_decode(&v, &a, (int *)&f10, &fc)) {
        vm->throw_error(0xe);
        return;
    }
    EngUnit *u;
    if (!fetch_unit(vm, &u))
        return;
    int r = ((B424750_d2 *)u)->army_teleport_units(a, b);
    VM_PUSH_LOCALVAL(vm, 1, r);
}
