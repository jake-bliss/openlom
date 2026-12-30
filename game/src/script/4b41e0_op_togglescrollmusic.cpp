#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w3a3.h"
void __cdecl op_togglescrollmusic(GameScript *vm)
{
    ((B4b40b0 *)&g_585408)->snd_play_faith_music(local_player_record_index);
}
