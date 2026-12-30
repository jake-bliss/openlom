#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
#include "../../include/lom/direct.h"
int G9Ni::net_sigs_unload()
{
    OutputDebugStringA("ASIGSSession::Close\n");
    i4 = 0;
    i0 = 0;
    if (h10 != 0) {
        i8 = 1;
        net_sigs_end_monitor_thread(&h10);
    }
    if (h24 != 0 && p30 != 0) {
        p30();
        OutputDebugStringA("Unloading SIGS DLL\n");
        FreeLibrary(h24);
        h24 = 0;
        ShowWindow(*(void **)((char *)&g_584ae8 + (832)), 9);
        SetForegroundWindow(*(void **)((char *)&g_584ae8 + (832)));
        SetFocus(*(void **)((char *)&g_584ae8 + (832)));
    }
    return 1;
}
