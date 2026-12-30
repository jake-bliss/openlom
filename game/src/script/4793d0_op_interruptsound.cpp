#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4a_p2.h"
void __cdecl op_interruptsound(GameScript *vm)
{
    g_5867a0 = -1;
    ((W4a2B478920 *)&g_585408)->sound_stop_owner_channels();
    g_5867a0 = -1;
    g_5867b4 = 0;
    ScriptValue v = vm->pop_inline();
    if (!vmc_dec_int(&v, &g_5867a4)) {
        vm->throw_error(0xe);
        return;
    }
    g_5867a8 = g_586774;
    ((W4a2B478920 *)&g_585408)->f478c00(g_5867a4);
}
