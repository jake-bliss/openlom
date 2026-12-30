#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
int G9Ring::ring_queue_push(void *p)
{
    int n = tail + 1;
    if (n >= cap)
        n = 0;
    if (n == head)
        return 0;
    memcpy(buf + esz * tail, p, esz);
    tail = n;
    return 1;
}
