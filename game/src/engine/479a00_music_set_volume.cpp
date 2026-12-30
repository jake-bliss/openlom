#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/ui_sound.h"
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
#include "../../include/lom/direct.h"
void G4CSndObj::music_set_volume(int v)
{
    if (f13b4 != 0) {
        EnterCriticalSection(snd_stream_critsec);
        G4CSn *p1 = f0fc0;
        f1368 = v;
        if (p1 != 0) {
            if (v <= -0x9c4)
                ((G4CPtr *)&f0fc0)->snd_stream_close();
            else
                p1->vol(v);
        }
        LeaveCriticalSection(snd_stream_critsec);
        if (p1 != 0)
            return;
        if (g_rec_5a8078[local_player_record_index].state == 2)
            snd_play_faith_music(local_player_record_index);
    }
}
