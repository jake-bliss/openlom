#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/ui_sound.h"
#include "../../include/lom/direct.h"
void G4CL2::path_job_queues_drain()
{
    int buf[62];
    if (on != 0) {
        int r = ((G4CL1 *)this)->path_job_pop_request(buf);
        while (r != 0)
            r = ((G4CL1 *)this)->path_job_pop_request(buf);
        EnterCriticalSection((char *)this + ( 148 ));
        r = path_job_pop_result(buf);
        while (r != 0)
            r = path_job_pop_result(buf);
        LeaveCriticalSection((char *)this + ( 148 ));
    }
}
