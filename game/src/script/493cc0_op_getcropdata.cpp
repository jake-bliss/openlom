#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2d_p3.h"
void __cdecl op_getcropdata(GameScript *vm)
{
    int id;
    {
        int i;
        float f;
        ScriptValue v = ((W2c1VM *)vm)->pop_raise_inline();
        if (!script_value_decode(&v, &id, &i, &f)) {
            vm->throw_error(0xe);
            return;
        }
    }
    int *p = ((B4928b0 *)imp_table)->graphic_get_crop(id);
    if (p == 0) {
        vm->set_error_message(g_55c598);
        return;
    }
    VM_PUSH_LOCALVAL(vm, 1, p[4]);
    VM_PUSH_LOCALVAL(vm, 1, p[0]);
    VM_PUSH_LOCALVAL(vm, 1, p[1]);
    VM_PUSH_LOCALVAL(vm, 1, p[2]);
    { ScriptValue r; r.tag = 1; r.i = p[3]; VM_PUSH_STRUCT(vm, r); }
}
