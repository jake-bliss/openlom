#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/ui_sound.h"
#include "../../include/lom/direct.h"
int G4CL1::path_job_pop_request(void *p)
{
    EnterCriticalSection((char *)this + ( 96 ));
    int r = q.ring_queue_pop(p);
    LeaveCriticalSection((char *)this + ( 96 ));
    return r;
}
