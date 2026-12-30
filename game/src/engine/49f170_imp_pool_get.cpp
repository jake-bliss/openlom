#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
G7Imp *G7ImpPool::imp_pool_get()
{
    G7Imp *p = head;
    if (p == 0)
        return new G7Imp;
    head = p->next;
    p->next = 0;
    p->imp_player_reset();
    return p;
}
