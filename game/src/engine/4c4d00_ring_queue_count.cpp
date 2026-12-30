#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
int G9Ring::ring_queue_count()
{
    int n = tail - head;
    if (n >= 0)
        return n;
    return cap + n;
}
