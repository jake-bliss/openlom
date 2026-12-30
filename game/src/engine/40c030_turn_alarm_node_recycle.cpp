#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/combat_time.h"
void G1BListB::turn_alarm_node_recycle(G1BNodeB *n)
{
    n->next = pool;
    pool = n;
}
