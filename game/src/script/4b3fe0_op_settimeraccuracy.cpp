#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2b.h"
void __cdecl op_settimeraccuracy(GameScript *vm)
{
    ((B4b32c0 *)music_stream)->snd_stream_close();
    ((B4b32c0 *)g_5864f4)->snd_stream_close();
    ScriptValue v = vm->pop_inline();
    int id;
    if (!vmc_dec_int_tp(v.tag, v.i, &id)) {
        vm->throw_error(0xe);
        return;
    }
    g_586790 = id;
}
