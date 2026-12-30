#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
#include "../../include/lom/direct.h"
int G7Sb::snd_stream_start_file(char *file, int slot)
{
    if (snd_directsound == 0)
        return 0;
    if ((slot != 0 || -0x9c4 < g_586770) && (slot != 1 || -0x9c4 < g_586778)) {
        snd_stream_close();
        EnterCriticalSection(snd_stream_critsec);
        state = 0;
        if (snd_stream_open_wav(file) == 0) {
            LeaveCriticalSection(snd_stream_critsec);
            return 0;
        }
        if (file != name)
            f53a090(name, str_format_s, file);
        LeaveCriticalSection(snd_stream_critsec);
    }
    return 1;
}
