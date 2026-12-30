#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/machine.h"
extern ScriptValue script_user_procs[45];
extern char g_5729dc[];
void __cdecl op_setuserproc(GameScript *vm)
{
    ScriptValue proc = vm->pop_inline();
    ScriptValue v = vm->pop_inline();
    int idx;
    if (!vmc_dec_int(&v, &idx)) {
        vm->throw_error(0xe);
        return;
    }
    if (idx < 0 || idx >= 45) {
        vm->set_error_message(g_5729dc);
        return;
    }
    script_user_procs[idx] = proc;
}
