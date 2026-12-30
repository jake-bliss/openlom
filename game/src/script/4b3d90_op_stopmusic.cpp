#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2a.h"
void __cdecl op_stopmusic(GameScript *vm)
{
    ((W2Mus *)music_stream)->snd_stream_close();
}
