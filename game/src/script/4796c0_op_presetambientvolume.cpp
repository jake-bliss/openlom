#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/machine.h"
#include "../../include/lom/game/script/ops_d.h"
void __cdecl op_presetambientvolume(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    int x;
    if (!vmc_dec_int(&v, &x)) {
        vm->throw_error(0xe);
        return;
    }
    if (lom_cld(8, &(snd_directsound))) {
        if (x > 100)
            x = 100;
        if (x < 0)
            x = 0;
        x = (100 - x) * 25;
        if (x > 0)
            x = -x;
        ambient_volume_setting = x;
        g_586780 = x;
    }
}
