#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/ui_sound.h"
#include "../../include/lom/direct.h"
int G4CL2::path_job_push_result(void *p)
{
    EnterCriticalSection((char *)this + ( 120 ));
    int r = q.ring_queue_push(p);
    LeaveCriticalSection((char *)this + ( 120 ));
    return r;
}
