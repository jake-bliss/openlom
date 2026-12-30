#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2c.h"
void __cdecl op_getdiplomaticdata(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    int id, out;
    if (!vmc_dec_int(&v, &id)) {
        vm->throw_error(0xe);
        return;
    }
    if (((B4bf8d0 *)g_584488)->diplomacy_data_get(id, &out) == 0)
        vm->set_error_message(script_msg_555b78);
    VM_PUSH_LOCALVAL(vm, 1, out);
}
