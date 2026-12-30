#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
int G9Ring::ring_queue_pop(void *p)
{
    if (head == tail)
        return 0;
    memcpy(p, buf + esz * head, esz);
    head = head + 1;
    if (head >= cap)
        head = 0;
    return 1;
}
