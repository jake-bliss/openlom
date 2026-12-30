#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/ui_sound.h"
#include "../../include/lom/direct.h"
int G4CL2::path_job_has_result()
{
    if (on == 0)
        return 0;
    EnterCriticalSection((char *)this + ( 120 ));
    int r = q.ring_queue_count();
    LeaveCriticalSection((char *)this + ( 120 ));
    return 0 < r;
}
