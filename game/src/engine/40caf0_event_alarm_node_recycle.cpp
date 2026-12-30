#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/combat_time.h"
void G1BListC::event_alarm_node_recycle(G1BNodeC *n)
{
    n->next = pool;
    pool = n;
}
