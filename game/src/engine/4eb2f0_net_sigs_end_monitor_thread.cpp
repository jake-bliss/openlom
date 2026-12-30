#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
#include "../../include/lom/direct.h"
int G9Ni::net_sigs_end_monitor_thread(void **ph)
{
    unsigned long w = WaitForSingleObject(*ph, 8000);
    void **h = ph;
    if (w == 0) {
        OutputDebugStringA("SIGSEndThread thread terminated AOK\n");
    } else if (w == 0x102) {
        OutputDebugStringA("SIGSEndThread thread failed to terminate\n");
    } else if (w == 0x80) {
        OutputDebugStringA("SIGSEndThread thread ABANDONED\n");
    } else if (w == 0xffffffff) {
        OutputDebugStringA("SIGSEndThread thread FAILED Wait\n");
        ph = 0;
        FormatMessageA(0x1100, 0, GetLastError(), 0x400, (char *)&ph, 0, 0);
        OutputDebugStringA((char *)ph);
        LocalFree(ph);
    }
    if (GetExitCodeThread(*h, &w) != 0) {
        if (w == 0) {
            OutputDebugStringA("SIGSEndThread Free Thread Resource\n");
        } else {
            OutputDebugStringA("SIGSEndThread Forced thread termination\n");
            TerminateThread(h, 0xfffffffe);
        }
        CloseHandle(*h);
    }
    *h = 0;
    return 1;
}
