#include "../../include/lom/unit.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/game/interface/ui_sound.h"
#include "../../include/lom/direct.h"
void G4CL2::path_job_queues_init(lom_iptr a, lom_iptr b)
{
    char *t = (char *)this;
    InitializeCriticalSection(t + ( 148 ));
    InitializeCriticalSection(t + ( 96 ));
    InitializeCriticalSection(t + ( 120 ));
    *(int *)(t + (172)) = 1;
    ((G4CCq *)(t + (16)))->ring_queue_init(0x32, 0xf8);
    ((G4CCq *)(t + (56)))->ring_queue_init(0x32, 0xf8);
#ifdef __LP64__
    ((G4CLQ *)this)->ev = (void *)a;
    ((G4CLQ *)this)->b = (int)b;
#else
    *(int *)t = a;
    *(int *)(t + 4) = b;
#endif
}
