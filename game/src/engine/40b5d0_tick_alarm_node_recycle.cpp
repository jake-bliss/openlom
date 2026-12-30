#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/combat_time.h"
void G1BListA::tick_alarm_node_recycle(G1BNodeA *n)
{
    n->next = pool;
    pool = n;
}
