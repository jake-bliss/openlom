#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2a.h"
void __cdecl op_fadeoutmusic(GameScript *vm)
{
    ((W2Snd *)&g_585408)->music_fade_out();
}
