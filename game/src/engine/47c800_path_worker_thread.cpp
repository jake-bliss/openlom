#include "../../include/lom/unit.h"
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void *, unsigned long);
#include "../../include/lom/game/interface/ui_sound.h"
#include "../../include/lom/direct.h"
#ifdef __LP64__
void __stdcall path_worker_thread(void *a)
{
    G4CL3 *c = (G4CL3 *)a;
    for (;;) {
        if (WaitForSingleObject(c->ev, 0xffffffff) == 0x102) continue;
        G4CLQ *q = (G4CLQ *)&c->sub;
        EnterCriticalSection(q->cs3);
        q->f68 = 1;
        while (q->path_job_pop_request(&g_583308) != 0) {
            if (g_583308.fl & 0x100) q->f47c350();
            else if (g_583308.fl & 1) q->f47c370(&g_583308);
            else if (g_583308.fl & 2) q->f47c280(&g_583308);
            else q->f47c040(&g_583308);
        }
        q->f68 = 0;
        LeaveCriticalSection(q->cs3);
    }
}
#else
void __stdcall path_worker_thread(void *a)
{
    char *t = (char *)a;
    for (;;) {
        if (WaitForSingleObject(*(void **)(t + 0x228b4), 0xffffffff) == 0x102) continue;
        EnterCriticalSection(t + 0x22928);
        G4CLQ *q = (G4CLQ *)(t + 0x228bc);
        *(int *)(t + 0x22924) = 1;
        while (q->path_job_pop_request(&g_583308) != 0) {
            if (g_583308.fl & 0x100) q->f47c350();
            else if (g_583308.fl & 1) q->f47c370(&g_583308);
            else if (g_583308.fl & 2) q->f47c280(&g_583308);
            else q->f47c040(&g_583308);
        }
        *(int *)(t + 0x22924) = 0;
        LeaveCriticalSection(t + 0x22928);
    }
}
#endif
