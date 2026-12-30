#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4a_p2.h"
void __cdecl op_setlastaudiosettings(GameScript *vm)
{
    ((W4a2B479a00 *)&g_585408)->music_set_volume(*(int *)(g_5aa12c + 0x18));
    ((W4a2B479a00 *)&g_585408)->sound_set_effects_volume(*(int *)(g_5aa12c + 0x1c));
    ((W4a2B479a00 *)&g_585408)->sound_set_speech_volume(*(int *)(g_5aa12c + 0x20));
    ((W4a2B479a00 *)&g_585408)->sound_set_ambient_volume(*(int *)(g_5aa12c + 0x24));
    g_586780 = ambient_volume_setting;
}
