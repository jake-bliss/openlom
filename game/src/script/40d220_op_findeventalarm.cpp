#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2b.h"
void __cdecl op_findeventalarm(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    if ((v.tag & 0xff) != 0) {
        if ((v.tag & 0xff) == 5 && !(v.tag & 0x100)) {
            int r = ((B40ca40 *)g_5aeea0)->event_alarm_list_find_by_key(v.tag, v.i);
            VM_PUSH_LOCALVAL(vm, 1, r);
        } else {
            vm->set_error_message(g_555764);
        }
    }
}
