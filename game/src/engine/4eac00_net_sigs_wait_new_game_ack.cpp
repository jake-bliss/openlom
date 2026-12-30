#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
#include "../../include/lom/direct.h"
int G9Ni::net_sigs_wait_new_game_ack()
{
    char m[28];
    for (;;) {
        if (WaitForSingleObject(ni_ack_event, 300) != 0x102)
            break;
        int p = PeekMessageA(m, 0, 0, 0, 0);
        while (p != 0) {
            if (*(int *)(m + 4) == 0x12)
                goto fail;
            if (GetMessageA(m, 0, 0, 0) != 0) {
                TranslateMessage(m);
                DispatchMessageA(m);
            }
            p = PeekMessageA(m, 0, 0, 0, 0);
        }
    }
    ResetEvent(ni_ack_event);
    if (i8 != 0) {
        OutputDebugStringA("NewGame NAK\n");
    fail:
        return 0;
    }
    OutputDebugStringA("NewGame ACK\n");
    return 1;
}
