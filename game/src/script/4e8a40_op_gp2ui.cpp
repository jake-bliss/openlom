#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2d_p3.h"
void __cdecl op_gp2ui(GameScript *vm)
{
    int a, id;
    EngUnit *u;
    {
        ScriptValue v = vm->pop_inline();
        if (!vmc_dec_int(&v, &a)) {
            vm->raise_error(0xe);
            return;
        }
    }
    {
        int i1;
        float f1;
        ScriptValue v = vm->pop_inline();
        if (!script_value_decode(&v, &id, &i1, &f1)) {
            vm->throw_error(0xe);
            return;
        }
    }
    if (fetch_unit(vm, &u)) {
        int r = ((B4e74a0 *)u)->army_group_position_to_unit_index(id, a);
        VM_PUSH_LOCALVAL(vm, 1, r);
    }
}
