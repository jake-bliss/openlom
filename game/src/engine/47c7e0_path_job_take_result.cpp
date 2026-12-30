#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/ui_sound.h"
#ifdef __LP64__
#define LOM_RT int
#define LOM_RETURN return
#else
#define LOM_RT void
#define LOM_RETURN
#endif
LOM_RT G4CL3::path_job_take_result(void *p)
{
    LOM_RETURN sub.path_job_pop_result(p);
}
