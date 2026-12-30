#include "../../include/lom/unit.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/game/interface/ui_sound.h"
#include "../../include/lom/direct.h"
void G4CL3::path_worker_start_thread()
{
    ev = CreateEventA(0, 0, 0, 0);
    th = f53aaa0((void *)path_worker_thread, 0, this);
    sub.path_job_queues_init((lom_iptr)ev, (lom_iptr)th);
}
