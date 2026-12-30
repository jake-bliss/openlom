#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4a_p1.h"
void __cdecl op_playmoodmusic(GameScript *vm)
{
    ((W4a1B4b3d20 *)&g_585408)->snd_start_mood_music();
}
