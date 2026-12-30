#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
#include "../../include/lom/direct.h"
void G9Cq::net_byte_queue_reset()
{
    EnterCriticalSection(cs);
    b = 0;
    a = 0;
    LeaveCriticalSection(cs);
}
