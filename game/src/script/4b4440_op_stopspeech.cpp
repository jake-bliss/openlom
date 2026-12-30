#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2a.h"
void __cdecl op_stopspeech(GameScript *vm)
{
    ((W2Mus *)g_5864f4)->snd_stream_close();
}
