#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4a_p1.h"
void __cdecl op_impplayer(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    int a;
    if (!vmc_dec_int(&v, &a)) {
        vm->throw_error(0xe);
        return;
    }
    void *p = ((W4a1B5a7b50 *)&g_reg_5a7b50)->graphic_get_imp(a);
    if (p == 0) {
        vm->set_error_message(g_55c8bc);
        return;
    }
    int r = ((W4a1B5a7b50 *)&g_reg_5a7b50)->graphic_new_imp_player(p);
    VM_PUSH_LOCALVAL(vm, 1, r);
}
