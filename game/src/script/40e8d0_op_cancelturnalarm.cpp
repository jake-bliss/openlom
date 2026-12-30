#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2b.h"
void __cdecl op_cancelturnalarm(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    int id;
    if (!vmc_dec_int_tp(v.tag, v.i, &id)) {
        vm->throw_error(0xe);
        return;
    }
    if (!((B40bf30 *)g_5aee8c)->turn_alarm_list_cancel(id))
        vm->set_error_message(g_555754);
}
