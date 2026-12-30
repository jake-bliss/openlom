#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2b.h"
void __cdecl op_setsoundfxvolume(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    int id;
    if (!vmc_dec_int_tp(v.tag, v.i, &id)) {
        vm->throw_error(0xe);
        return;
    }
    if (id > 100)
        id = 100;
    if (id < 0)
        id = 0;
    int a = (100 - id) * 25;
    if (a > 0)
        a = -a;
    ((B479b40 *)&g_585408)->sound_set_effects_volume(a);
}
