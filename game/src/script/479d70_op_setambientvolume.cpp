#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4a_p2.h"
void __cdecl op_setambientvolume(GameScript *vm)
{
    int vol;
    ScriptValue v = vm->pop_inline();
    if (!vmc_dec_int(&v, &vol)) {
        vm->throw_error(0xe);
        return;
    }
    if (vol > 100)
        vol = 100;
    if (vol < 0)
        vol = 0;
    int a = (100 - vol) * 25;
    if (a > 0)
        a = -a;
    ((W4a2B479a00 *)&g_585408)->sound_set_ambient_volume(a);
    g_5863b4 = -1;
    if (vol > 0)
        ((W4a2B47af50 *)g_5ae958)->f47af50();
}
