#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
#ifdef __LP64__
#define LOM_RT int
#define LOM_RETURN return
#else
#define LOM_RT void
#define LOM_RETURN
#endif
LOM_RT G7Ow::net_request_leader(int a)
{
    LOM_RETURN ((G7GsB *)&g_state)->f4b7b10((o ? ((G5Net *)o)->net_local_computer_id() : 1) - 1, a);
}
