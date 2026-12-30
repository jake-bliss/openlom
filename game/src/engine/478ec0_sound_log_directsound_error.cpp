#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/ui_sound.h"
#include "../../include/lom/direct.h"
void __cdecl sound_log_directsound_error(const char *ctx, int hr)
{
    char buf[1000];
    const char *nm;
    if (ctx == 0)
        ctx = "";
    switch (hr) {
    case 0x80070057:
        nm = "DSERR_INVALIDPARAM";
        break;
    case 0x8007000e:
        nm = "DSERR_OUTOFMEMORY";
        break;
    case 0x8878000a:
        nm = "DSERR_ALLOCATED";
        break;
    case 0x88780032:
        nm = "DSERR_INVALIDCALL";
        break;
    case 0x887800aa:
        nm = "DSERR_UNINITIALIZED";
        break;
    default:
        nm = 0;
        break;
    }
    if (nm == 0)
        f53a090(buf, " DirectSound error %d %s\r\n", hr, ctx);
    else
        f53a090(buf, " DirectSound error %s %s\r\n", nm, ctx);
    OutputDebugStringA(buf);
}
