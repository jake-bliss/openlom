#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
#include "../../include/lom/direct.h"
void G7Sb::snd_stream_close()
{
    if (lom_cld(8, &(snd_directsound)) != 0) {
        EnterCriticalSection(snd_stream_critsec);
        if (s != 0) {
            s->vt->stop(s);
            s->vt->rel(s);
            s = 0;
        }
        if (fp != 0) {
            eng_free(fp);
            fp = 0;
        }
        LeaveCriticalSection(snd_stream_critsec);
    }
}
