#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/machine.h"
extern ScriptValue script_user_procs[45];
extern char g_572a00[];
void __cdecl op_getuserproc(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    int idx;
    if (!vmc_dec_int(&v, &idx)) {
        vm->throw_error(0xe);
        return;
    }
    if (idx < 0 || idx >= 45) {
        vm->set_error_message(g_572a00);
        return;
    }
    vm_push_valarg(vm, script_user_procs[idx]);
}
