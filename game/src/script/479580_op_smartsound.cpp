#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w3a2.h"
void __cdecl op_smartsound(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    int x;
    if (!vmc_dec_int(&v, &x)) {
        vm->throw_error(0xe);
        return;
    }
    ((B4794b0 *)&g_585408)->sound_play_smart(x);
}
