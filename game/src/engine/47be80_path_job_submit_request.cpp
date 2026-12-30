#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/ui_sound.h"
#include "../../include/lom/direct.h"
int G4CLQ::path_job_submit_request(void *p)
{
    unsigned c[3];
    EnterCriticalSection(cs1);
    int r = q1.ring_queue_push(p);
    LeaveCriticalSection(cs1);
    while (r == 0) {
        G4CCur cur = g_5a9e04.cursor_save_state();
        g_5a9e04.cursor_show_wait();
        Sleep(100);
        g_5a9e04.cursor_restore_state(&cur);
        EnterCriticalSection(cs1);
        r = q1.ring_queue_push(p);
        LeaveCriticalSection(cs1);
    }
    SetEvent(ev);
    return 1;
}
