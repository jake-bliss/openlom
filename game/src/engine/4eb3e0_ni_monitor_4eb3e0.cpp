#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
#include "../../include/lom/direct.h"
int f4eb3e0()
{
    OutputDebugStringA("MonitorThread-Birth\n");
    int v = g_58471c->i8;
    for (;;) {
        if (v != 0)
            break;
        if (g_58471c->net_sigs_connection_status() == 0) {
            OutputDebugStringA("MonitorThread-Disconnect\n");
            g_58471c->i8 = 1;
            SetEvent(ni_ack_event);
            break;
        }
        if (g_58471c->net_sigs_poll_connect_status() != 0) {
            OutputDebugStringA("MonitorThread-GameStart\n");
            SetEvent(ni_ack_event);
            if (IsIconic(*(void **)((char *)&g_584ae8 + (832))) != 0)
                ShowWindow(*(void **)((char *)&g_584ae8 + (832)), 9);
            SetForegroundWindow(*(void **)((char *)&g_584ae8 + (832)));
            SetFocus(*(void **)((char *)&g_584ae8 + (832)));
            v = g_58471c->net_sigs_poll_connect_status();
            while (v != 0) {
                Sleep(0x15e);
                v = g_58471c->net_sigs_poll_connect_status();
            }
            OutputDebugStringA("MonitorThread-GameEnd\n");
        }
        Sleep(0x15e);
        v = g_58471c->i8;
    }
    OutputDebugStringA("MonitorThread-Death\n");
    CloseHandle(ni_ack_event);
    return 0;
}
