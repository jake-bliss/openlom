#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2b.h"
void __cdecl op_setcitycombatscale(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    float h;
    if (!w2b_cvt_f(&v, &h)) {
        vm->throw_error(0xe);
        return;
    }
    if (!((B505a30 *)&g_584ae8)->f505a30(h))
        vm->set_error_message(msg_failed);
}
