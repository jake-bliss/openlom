#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap213.h"

#include "../../include/lom/game/script/ops_w4a_p3.h"
#include "../../include/lom/uslot.h"
void __cdecl op_virtualunitselectspeak(GameScript *vm)
{
    int id;
    ScriptValue v = vm->pop_inline();
    if (!vmc_dec_int(&v, &id)) {
        vm->throw_error(0xe);
        return;
    }
    W4a3B41ecf0 *s = (W4a3B41ecf0 *)((W4a3B521e00 *)USLOT(*(char **)g_5869f4, id))->f521e00();
    g_5867a0 = -1000;
    ((W4a3B478920 *)&g_585408)->sound_stop_owner_channels();
    if (s != 0) {
        int n = s->f41ecf0(0x17);
        if (n >= 0) {
            g_5867a8 = g_586778;
            g_5867b0 = 0;
            g_5867a4 = n;
            g_5867a0 = -1000;
            g_5867b4 = 0;
            ((W4a3B478920 *)&g_585408)->f478c00(n);
        }
    }
}
